import assert from "node:assert/strict"
import { test } from "node:test"

import * as S from "@xieyuheng/sexp.ts"

import * as M from "./index.ts"

test("parseExp -- Chinese quote keyword", () => {
  const sexp = S.parseSexp({ path: "[test]" }, "(@引述 (a b c))")
  const exp = M.parseExp(sexp)
  assert.equal(exp.kind, "QuoteExp")

  try {
    M.setLang("zh")
    assert.equal(M.formatExp(exp), "(@引述 (a b c))")
  } finally {
    M.setLang("en")
  }
})
