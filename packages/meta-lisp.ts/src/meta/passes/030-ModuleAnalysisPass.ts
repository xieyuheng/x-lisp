import assert from "node:assert"
import fs from "node:fs"
import Path from "node:path"

import * as S from "@xieyuheng/sexp.ts"
import { writeln } from "@xieyuheng/std.ts/file"
import { setDifference } from "@xieyuheng/std.ts/set"

import * as M from "../../meta/index.ts"

export type ModuleAnalysisReport = {
  fragmentScopes: Map<string, FragmentScope>
  outcome: M.Outcome
}

type ModName = string
type Name = string
type PkgName = string
type Prefix = string

type NameGroupByMod = Map<ModName, Set<Name>>

export type FragmentScope = {
  modName: ModName
  importedNames: Map<Name, { pkgName: PkgName; modName: ModName; name: Name }>
  importedPrefixes: Map<Prefix, { pkgName: PkgName; modName: ModName }>
}

export function ModuleAnalysisPass(pkg: M.Package): ModuleAnalysisReport {
  const fragmentScopes = new Map<string, FragmentScope>()
  const moduleAnalysisReport: ModuleAnalysisReport = {
    fragmentScopes,
    outcome: "OutcomeOk",
  }

  for (const [fragmentId, fragment] of pkg.fragments) {
    const scope = makeFragmentScope(fragment.modName)
    fragmentScopes.set(fragmentId, scope)
    for (const stmt of fragment.stmts) {
      if (ensureImportedModExists(pkg, stmt) === "OutcomeError") {
        moduleAnalysisReport.outcome = "OutcomeError"
      } else if (submitImport(pkg, scope, stmt) === "OutcomeError") {
        moduleAnalysisReport.outcome = "OutcomeError"
      }
    }
  }

  if (pkg.config.compiler.dump) {
    dumpModuleAnalysisReport(moduleAnalysisReport, pkg)
  }

  return moduleAnalysisReport
}

function makeFragmentScope(modName: ModName): FragmentScope {
  return {
    modName,
    importedNames: new Map(),
    importedPrefixes: new Map(),
  }
}

function submitImport(
  pkg: M.Package,
  scope: FragmentScope,
  stmt: M.Stmt<M.Exp>,
): M.Outcome {
  switch (stmt.kind) {
    case "ImportStmt": {
      const pending = new Map<
        Name,
        { pkgName: PkgName; modName: ModName; name: Name }
      >()
      for (const clause of stmt.clauses) {
        const { pkgName, modName } = clause.modRef
        const privateNames = lookupModPrivateNames(pkg, pkgName, modName)
        for (const name of clause.names) {
          if (privateNames.has(name)) continue
          if (pending.has(name)) {
            reportDuplicateImportedName(name, clause.location)
            return "OutcomeError"
          }
          pending.set(name, { pkgName, modName, name })
        }
      }
      for (const [name, entry] of pending) {
        scope.importedNames.set(name, entry)
      }
      return "OutcomeOk"
    }

    case "ImportPrefixStmt": {
      const pending = new Map<Prefix, { pkgName: PkgName; modName: ModName }>()
      for (const clause of stmt.clauses) {
        if (pending.has(clause.prefix)) {
          reportDuplicateImportedPrefix(clause.prefix, clause.prefixLocation)
          return "OutcomeError"
        }
        pending.set(clause.prefix, {
          pkgName: clause.modRef.pkgName,
          modName: clause.modRef.modName,
        })
      }
      for (const [prefix, entry] of pending) {
        scope.importedPrefixes.set(prefix, entry)
      }
      return "OutcomeOk"
    }

    case "ImportAllStmt": {
      const currentModDefinedNames = lookupModDefinedNames(
        pkg,
        "self",
        scope.modName,
      )
      const pending = new Map<
        Name,
        { pkgName: PkgName; modName: ModName; name: Name }
      >()
      for (const modRef of stmt.moduleRefs) {
        const { pkgName, modName } = modRef
        const publicNames = lookupModPublicNames(pkg, pkgName, modName)
        for (const name of publicNames) {
          // - why: skip names already defined in the current module,
          //   so that local definitions can override imported ones.
          if (currentModDefinedNames.has(name)) continue
          if (pending.has(name)) {
            reportDuplicateImportedName(name, modRef.location)
            return "OutcomeError"
          }
          pending.set(name, { pkgName, modName, name })
        }
      }
      for (const [name, entry] of pending) {
        scope.importedNames.set(name, entry)
      }
      return "OutcomeOk"
    }

    default: {
      return "OutcomeOk"
    }
  }
}

function ensureImportedModExists(
  pkg: M.Package,
  stmt: M.Stmt<M.Exp>,
): M.Outcome {
  switch (stmt.kind) {
    case "ImportStmt": {
      return ensureModuleRefsExist(
        pkg,
        stmt.clauses.map((clause) => clause.modRef),
      )
    }

    case "ImportPrefixStmt": {
      return ensureModuleRefsExist(
        pkg,
        stmt.clauses.map((clause) => clause.modRef),
      )
    }

    case "ImportAllStmt": {
      return ensureModuleRefsExist(pkg, stmt.moduleRefs)
    }

    default: {
      return "OutcomeOk"
    }
  }
}

function ensureModuleRefsExist(
  pkg: M.Package,
  moduleRefs: Array<M.ModRef>,
): M.Outcome {
  let outcome: M.Outcome = "OutcomeOk"
  for (const modRef of moduleRefs) {
    outcome = M.outcomeConj([
      outcome,
      ensureModExists(pkg, modRef.pkgName, modRef.modName, modRef.location),
    ])
  }
  return outcome
}

function reportDuplicateImportedName(
  name: Name,
  location: S.SourceLocation,
): void {
  if (M.lang === "zh") {
    writeln(S.sourceLocationReport(location, `重复导入的名字：${name}`))
  } else {
    writeln(
      S.sourceLocationReport(location, `duplicate imported name: ${name}`),
    )
  }
}

function reportDuplicateImportedPrefix(
  prefix: Prefix,
  location: S.SourceLocation,
): void {
  if (M.lang === "zh") {
    writeln(S.sourceLocationReport(location, `重复导入的前缀：${prefix}`))
  } else {
    writeln(
      S.sourceLocationReport(location, `duplicate imported prefix: ${prefix}`),
    )
  }
}

function ensureModExists(
  pkg: M.Package,
  pkgName: PkgName,
  modName: ModName,
  location: S.SourceLocation,
): M.Outcome {
  if (pkgName === "self") {
    for (const fragment of pkg.fragments.values()) {
      if (fragment.modName === modName) return "OutcomeOk"
    }

    if (M.lang === "zh") {
      writeln(S.sourceLocationReport(location, `未定义的模块：${modName}`))
    } else {
      writeln(S.sourceLocationReport(location, `undefined module: ${modName}`))
    }
    return "OutcomeError"
  } else {
    const dependency = pkg.dependencies.get(pkgName)
    if (!dependency) {
      if (M.lang === "zh") {
        writeln(S.sourceLocationReport(location, `未定义的包：${pkgName}`))
      } else {
        writeln(
          S.sourceLocationReport(location, `undefined package: ${pkgName}`),
        )
      }
      return "OutcomeError"
    }

    for (const fragment of dependency.fragments.values()) {
      if (fragment.modName === modName) return "OutcomeOk"
    }

    if (M.lang === "zh") {
      writeln(
        S.sourceLocationReport(location, `未定义的模块：${pkgName}/${modName}`),
      )
    } else {
      writeln(
        S.sourceLocationReport(
          location,
          `undefined module: ${pkgName}/${modName}`,
        ),
      )
    }
    return "OutcomeError"
  }
}

function lookupPackage(pkg: M.Package, pkgName: PkgName): M.Package {
  if (pkgName === "self") {
    return pkg
  } else {
    const dependency = pkg.dependencies.get(pkgName)
    assert(dependency)
    return dependency
  }
}

function lookupModDefinedNames(
  pkg: M.Package,
  pkgName: PkgName,
  modName: ModName,
): Set<Name> {
  return (
    collectDefinedNames(lookupPackage(pkg, pkgName)).get(modName) ?? new Set()
  )
}

function lookupModPrivateNames(
  pkg: M.Package,
  pkgName: PkgName,
  modName: ModName,
): Set<Name> {
  return (
    collectPrivateNames(lookupPackage(pkg, pkgName)).get(modName) ?? new Set()
  )
}

function lookupModPublicNames(
  pkg: M.Package,
  pkgName: PkgName,
  modName: ModName,
): Set<Name> {
  return setDifference(
    lookupModDefinedNames(pkg, pkgName, modName),
    lookupModPrivateNames(pkg, pkgName, modName),
  )
}

function collectNamesByMod(
  pkg: M.Package,
  extract: (fragment: M.Fragment) => Array<Name>,
): NameGroupByMod {
  const result = new Map<ModName, Set<Name>>()
  for (const fragment of pkg.fragments.values()) {
    let names = result.get(fragment.modName)
    if (!names) {
      names = new Set()
      result.set(fragment.modName, names)
    }
    for (const name of extract(fragment)) {
      names.add(name)
    }
  }
  return result
}

function collectDefinedNames(pkg: M.Package): NameGroupByMod {
  return collectNamesByMod(pkg, (fragment) => [...M.fragmentNames(fragment)])
}

function collectPrivateNames(pkg: M.Package): NameGroupByMod {
  return collectNamesByMod(pkg, (fragment) =>
    fragment.stmts
      .filter((stmt): stmt is M.PrivateStmt => stmt.kind === "PrivateStmt")
      .flatMap((stmt) => stmt.names),
  )
}

function dumpModuleAnalysisReport(
  result: ModuleAnalysisReport,
  pkg: M.Package,
): void {
  const dir = Path.join(M.packageOutputDirectory(pkg), "dump")
  fs.mkdirSync(dir, { recursive: true })
  const file = Path.join(dir, "030-module-analysis-report.dump")
  const content = formatModuleAnalysisReport(result, false)
  fs.writeFileSync(file, content + "\n", "utf-8")
}

function formatModuleAnalysisReport(
  result: ModuleAnalysisReport,
  debug: boolean,
): string {
  const lines: Array<string> = []
  lines.push("(module-analysis-report")

  lines.push("  (fragment-scopes")
  for (const [fragmentId, scope] of sortedEntries(result.fragmentScopes)) {
    lines.push(`    ("${fragmentId}"`)
    lines.push(`      (mod-name ${scope.modName})`)
    if (debug) {
      lines.push("      (imported-names")
      for (const [name, entry] of sortedEntries(scope.importedNames)) {
        lines.push(
          `        (${name} ${entry.pkgName}/${entry.modName}/${entry.name})`,
        )
      }
      closeTop(lines)
      lines.push("      (imported-prefixes")
      for (const [prefix, entry] of sortedEntries(scope.importedPrefixes)) {
        lines.push(`        (${prefix} ${entry.pkgName}/${entry.modName})`)
      }
      closeTop(lines)
    } else {
      lines.push(`      (imported-names ${scope.importedNames.size})`)
      lines.push(`      (imported-prefixes ${scope.importedPrefixes.size})`)
    }
    closeTop(lines)
  }
  closeTop(lines)

  closeTop(lines)
  return lines.join("\n")
}

function sortedEntries<K extends string, V>(map: Map<K, V>): Array<[K, V]> {
  return [...map].sort((a, b) => cmp(a[0], b[0]))
}

function closeTop(lines: Array<string>): void {
  const i = lines.length - 1
  lines[i] = lines[i] + ")"
}

function cmp(a: string, b: string): number {
  return a < b ? -1 : a > b ? 1 : 0
}
