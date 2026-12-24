import { zeroLocation } from "@xieyuheng/sexp.ts"

import * as M from "../../meta/index.ts"

export function ModulePreludePass(pkg: M.Package): void {
  for (const fragment of pkg.fragments.values()) {
    for (const [pkgName, modules] of Object.entries(pkg.config.prelude)) {
      for (const modName of modules) {
        const location = zeroLocation(fragment.path)
        fragment.stmts.unshift(
          M.ImportAllStmt([M.ModRef(pkgName, modName, location)], location),
        )
      }
    }
  }
}
