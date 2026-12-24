import assert from "node:assert/strict"
import { test } from "node:test"

import * as S from "@xieyuheng/sexp.ts"

import * as M from "./index.ts"

function parseStmt(source: string): M.Stmt<M.Exp> {
  return M.parseStmt(S.parseSexp({ path: "[test]" }, source))
}

function formatStmt(stmt: M.Stmt<M.Exp>): string {
  return M.formatStmt(stmt, M.formatExp)
}

test("parseStmt -- import", () => {
  const empty = parseStmt("(import)")
  assert.equal(empty.kind, "ImportStmt")
  assert.equal(formatStmt(empty), "(import)")

  const stmt = parseStmt("(import (foo a b) (meta-math/math is-even is-odd))")
  assert.equal(stmt.kind, "ImportStmt")
  assert.equal(stmt.clauses.length, 2)
  assert.equal(stmt.clauses[0].modRef.pkgName, "self")
  assert.equal(stmt.clauses[0].modRef.modName, "foo")
  assert.deepEqual(stmt.clauses[0].names, ["a", "b"])
  assert.equal(stmt.clauses[1].modRef.pkgName, "meta-math")
  assert.equal(stmt.clauses[1].modRef.modName, "math")
  assert.deepEqual(stmt.clauses[1].names, ["is-even", "is-odd"])
  assert.equal(
    formatStmt(stmt),
    "(import (foo a b) (meta-math/math is-even is-odd))",
  )
})

test("parseStmt -- import-prefix", () => {
  const empty = parseStmt("(import-prefix)")
  assert.equal(empty.kind, "ImportPrefixStmt")
  assert.equal(formatStmt(empty), "(import-prefix)")

  const stmt = parseStmt("(import-prefix (foo prefix) (meta-math/math mm))")
  assert.equal(stmt.kind, "ImportPrefixStmt")
  assert.equal(stmt.clauses.length, 2)
  assert.equal(stmt.clauses[0].modRef.pkgName, "self")
  assert.equal(stmt.clauses[0].modRef.modName, "foo")
  assert.equal(stmt.clauses[0].prefix, "prefix")
  assert.equal(stmt.clauses[1].modRef.pkgName, "meta-math")
  assert.equal(stmt.clauses[1].modRef.modName, "math")
  assert.equal(stmt.clauses[1].prefix, "mm")
  assert.equal(
    formatStmt(stmt),
    "(import-prefix (foo prefix) (meta-math/math mm))",
  )
})

test("parseStmt -- import-all", () => {
  const empty = parseStmt("(import-all)")
  assert.equal(empty.kind, "ImportAllStmt")
  assert.equal(formatStmt(empty), "(import-all)")

  const stmt = parseStmt("(import-all foo meta-math/math)")
  assert.equal(stmt.kind, "ImportAllStmt")
  assert.equal(stmt.moduleRefs.length, 2)
  assert.equal(stmt.moduleRefs[0].pkgName, "self")
  assert.equal(stmt.moduleRefs[0].modName, "foo")
  assert.equal(stmt.moduleRefs[1].pkgName, "meta-math")
  assert.equal(stmt.moduleRefs[1].modName, "math")
  assert.equal(formatStmt(stmt), "(import-all foo meta-math/math)")
})

test("parseStmt -- Chinese import-prefix", () => {
  try {
    M.setLang("zh")
    const stmt = parseStmt("(导入前缀 (foo prefix))")
    assert.equal(stmt.kind, "ImportPrefixStmt")
    assert.equal(formatStmt(stmt), "(导入前缀 (foo prefix))")
  } finally {
    M.setLang("en")
  }
})

test("parseStmt -- rejects old syntax and malformed clauses", () => {
  assert.throws(() => parseStmt("(import foo a b)"))
  assert.throws(() => parseStmt("(import-as foo a)"))
  assert.throws(() => parseStmt("(import (foo/bar/baz a))"))
  assert.throws(() => parseStmt("(import-prefix (foo))"))
  assert.throws(() => parseStmt("(import-prefix (foo p extra))"))
})
