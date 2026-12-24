import { type Sexp, type SourceLocation } from "@xieyuheng/sexp.ts"

import * as M from "../index.ts"
import { type Lang } from "../language/Lang.ts"

export type { Lang }

export type Stmt<E> =
  | ImportStmt
  | ImportPrefixStmt
  | ImportAllStmt
  | DefineFunctionStmt<E>
  | DefineVariableStmt<E>
  | DefineTestStmt<E>
  | DefineTypeStmt<E>
  | DefineEnumStmt<E>
  | DefineAlgebraicTypeStmt<E>
  | DefineStructStmt<E>
  | DefineStructTypeStmt<E>
  | DefineOpaqueTypeStmt<E>
  | ClaimStmt<E>
  | ClaimTypeStmt
  | AdmitStmt<E>
  | PrivateStmt
  | ExemptStmt
  | DeclareModuleStmt
  | DeclarePrimitiveFunctionStmt
  | DeclarePrimitiveVariableStmt
  | CommentStmt

export type ModRef = {
  pkgName: string
  modName: string
  location: SourceLocation
}

export function ModRef(
  pkgName: string,
  modName: string,
  location: SourceLocation,
): ModRef {
  return {
    pkgName,
    modName,
    location,
  }
}

export type ImportClause = {
  modRef: ModRef
  names: Array<string>
  location: SourceLocation
}

export function ImportClause(
  modRef: ModRef,
  names: Array<string>,
  location: SourceLocation,
): ImportClause {
  return {
    modRef,
    names,
    location,
  }
}

export type ImportPrefixClause = {
  modRef: ModRef
  prefix: string
  prefixLocation: SourceLocation
}

export function ImportPrefixClause(
  modRef: ModRef,
  prefix: string,
  prefixLocation: SourceLocation,
): ImportPrefixClause {
  return {
    modRef,
    prefix,
    prefixLocation,
  }
}

export type ImportStmt = {
  kind: "ImportStmt"
  clauses: Array<ImportClause>
  location: SourceLocation
}

export function ImportStmt(
  clauses: Array<ImportClause>,
  location: SourceLocation,
): ImportStmt {
  return {
    kind: "ImportStmt",
    clauses,
    location,
  }
}

export type ImportPrefixStmt = {
  kind: "ImportPrefixStmt"
  clauses: Array<ImportPrefixClause>
  location: SourceLocation
}

export function ImportPrefixStmt(
  clauses: Array<ImportPrefixClause>,
  location: SourceLocation,
): ImportPrefixStmt {
  return {
    kind: "ImportPrefixStmt",
    clauses,
    location,
  }
}

export type ImportAllStmt = {
  kind: "ImportAllStmt"
  moduleRefs: Array<ModRef>
  location: SourceLocation
}

export function ImportAllStmt(
  moduleRefs: Array<ModRef>,
  location: SourceLocation,
): ImportAllStmt {
  return {
    kind: "ImportAllStmt",
    moduleRefs,
    location,
  }
}

export type DefineFunctionStmt<E> = {
  kind: "DefineFunctionStmt"
  name: string
  parameters: Array<string>
  body: E
  location: SourceLocation
}

export function DefineFunctionStmt<E>(
  name: string,
  parameters: Array<string>,
  body: E,
  location: SourceLocation,
): DefineFunctionStmt<E> {
  return {
    kind: "DefineFunctionStmt",
    name,
    parameters,
    body,
    location,
  }
}

export type DefineVariableStmt<E> = {
  kind: "DefineVariableStmt"
  name: string
  body: E
  location: SourceLocation
}

export function DefineVariableStmt<E>(
  name: string,
  body: E,
  location: SourceLocation,
): DefineVariableStmt<E> {
  return {
    kind: "DefineVariableStmt",
    name,
    body,
    location,
  }
}

export type DefineTestStmt<E> = {
  kind: "DefineTestStmt"
  name: string
  body: E
  location: SourceLocation
}

export function DefineTestStmt<E>(
  name: string,
  body: E,
  location: SourceLocation,
): DefineTestStmt<E> {
  return {
    kind: "DefineTestStmt",
    name,
    body,
    location,
  }
}

export type DefineTypeStmt<E> = {
  kind: "DefineTypeStmt"
  name: string
  parameters: Array<string>
  body: E
  location: SourceLocation
}

export function DefineTypeStmt<E>(
  name: string,
  parameters: Array<string>,
  body: E,
  location: SourceLocation,
): DefineTypeStmt<E> {
  return {
    kind: "DefineTypeStmt",
    name,
    parameters,
    body,
    location,
  }
}

export type DefineEnumStmt<E> = {
  kind: "DefineEnumStmt"
  typeConstructor: PreTypeConstructor
  dataConstructors: Array<PreDataConstructor>
  lang: Lang
  location: SourceLocation
}

export function DefineEnumStmt<E>(
  typeConstructor: PreTypeConstructor,
  dataConstructors: Array<PreDataConstructor>,
  lang: Lang,
  location: SourceLocation,
): DefineEnumStmt<E> {
  return {
    kind: "DefineEnumStmt",
    typeConstructor,
    dataConstructors,
    lang,
    location,
  }
}

export type DefineStructStmt<E> = {
  kind: "DefineStructStmt"
  typeConstructor: PreTypeConstructor
  fields: Array<PreDataField>
  lang: Lang
  location: SourceLocation
}

export function DefineStructStmt<E>(
  typeConstructor: PreTypeConstructor,
  fields: Array<PreDataField>,
  lang: Lang,
  location: SourceLocation,
): DefineStructStmt<E> {
  return {
    kind: "DefineStructStmt",
    typeConstructor,
    fields,
    lang,
    location,
  }
}

export type PreTypeConstructor = {
  name: string
  parameters: Array<string>
  location: SourceLocation
}

export type PreDataField = {
  name: string
  type: M.Exp
  location: SourceLocation
}

export type PreInterfaceEntry<E> = {
  name: string
  type: E
  location: SourceLocation
}

export type PreDataConstructor = {
  name: string
  fields: Array<PreDataField>
  location: SourceLocation
}

export type DefineStructTypeStmt<E> = {
  kind: "DefineStructTypeStmt"
  typeConstructor: PreTypeConstructor
  dataConstructor: ExplicitDataConstructor<E>
  lang: Lang
  location: SourceLocation
}

export function DefineStructTypeStmt<E>(
  typeConstructor: PreTypeConstructor,
  dataConstructor: ExplicitDataConstructor<E>,
  lang: Lang,
  location: SourceLocation,
): DefineStructTypeStmt<E> {
  return {
    kind: "DefineStructTypeStmt",
    typeConstructor,
    dataConstructor,
    lang,
    location,
  }
}

export type DefineOpaqueTypeStmt<E> = {
  kind: "DefineOpaqueTypeStmt"
  typeConstructor: PreTypeConstructor
  representationType: E
  interfaceEntries: Array<PreInterfaceEntry<E>>
  location: SourceLocation
}

export function DefineOpaqueTypeStmt<E>(
  typeConstructor: PreTypeConstructor,
  representationType: E,
  interfaceEntries: Array<PreInterfaceEntry<E>>,
  location: SourceLocation,
): DefineOpaqueTypeStmt<E> {
  return {
    kind: "DefineOpaqueTypeStmt",
    typeConstructor,
    representationType,
    interfaceEntries,
    location,
  }
}

export type ExplicitDataField<E> = {
  name: string
  type: E
  accessorName: string
  modifierName?: string
  location: SourceLocation
}

export type ExplicitDataConstructor<E> = {
  name: string
  fields: Array<ExplicitDataField<E>>
  predicate: string
  location: SourceLocation
}

export type DefineAlgebraicTypeStmt<E> = {
  kind: "DefineAlgebraicTypeStmt"
  typeConstructor: PreTypeConstructor
  dataConstructors: Array<ExplicitDataConstructor<E>>
  location: SourceLocation
}

export function DefineAlgebraicTypeStmt<E>(
  typeConstructor: PreTypeConstructor,
  dataConstructors: Array<ExplicitDataConstructor<E>>,
  location: SourceLocation,
): DefineAlgebraicTypeStmt<E> {
  return {
    kind: "DefineAlgebraicTypeStmt",
    typeConstructor,
    dataConstructors,
    location,
  }
}

export type ClaimStmt<E> = {
  kind: "ClaimStmt"
  name: string
  type: E
  location: SourceLocation
}

export function ClaimStmt<E>(
  name: string,
  type: E,
  location: SourceLocation,
): ClaimStmt<E> {
  return {
    kind: "ClaimStmt",
    name,
    type,
    location,
  }
}

export type ClaimTypeStmt = {
  kind: "ClaimTypeStmt"
  name: string
  location: SourceLocation
}

export function ClaimTypeStmt(
  name: string,
  location: SourceLocation,
): ClaimTypeStmt {
  return {
    kind: "ClaimTypeStmt",
    name,
    location,
  }
}

export type AdmitStmt<E> = {
  kind: "AdmitStmt"
  name: string
  type: E
  location: SourceLocation
}

export function AdmitStmt<E>(
  name: string,
  type: E,
  location: SourceLocation,
): AdmitStmt<E> {
  return {
    kind: "AdmitStmt",
    name,
    type,
    location,
  }
}

export type ExemptStmt = {
  kind: "ExemptStmt"
  names: Array<string>
  location: SourceLocation
}

export function ExemptStmt(
  names: Array<string>,
  location: SourceLocation,
): ExemptStmt {
  return {
    kind: "ExemptStmt",
    names,
    location,
  }
}

export type PrivateStmt = {
  kind: "PrivateStmt"
  names: Array<string>
  location: SourceLocation
}

export function PrivateStmt(
  names: Array<string>,
  location: SourceLocation,
): PrivateStmt {
  return {
    kind: "PrivateStmt",
    names,
    location,
  }
}

export type DeclareModuleStmt = {
  kind: "DeclareModuleStmt"
  name: string
  location: SourceLocation
}

export function DeclareModuleStmt(
  name: string,
  location: SourceLocation,
): DeclareModuleStmt {
  return {
    kind: "DeclareModuleStmt",
    name,
    location,
  }
}

export type DeclarePrimitiveFunctionStmt = {
  kind: "DeclarePrimitiveFunctionStmt"
  name: string
  arity: number
  location: SourceLocation
}

export function DeclarePrimitiveFunctionStmt(
  name: string,
  arity: number,
  location: SourceLocation,
): DeclarePrimitiveFunctionStmt {
  return {
    kind: "DeclarePrimitiveFunctionStmt",
    name,
    arity,
    location,
  }
}

export type DeclarePrimitiveVariableStmt = {
  kind: "DeclarePrimitiveVariableStmt"
  name: string
  location: SourceLocation
}

export function DeclarePrimitiveVariableStmt(
  name: string,
  location: SourceLocation,
): DeclarePrimitiveVariableStmt {
  return {
    kind: "DeclarePrimitiveVariableStmt",
    name,
    location,
  }
}

export type CommentStmt = {
  kind: "CommentStmt"
  sexps: Array<Sexp>
  location: SourceLocation
}

export function CommentStmt(
  sexps: Array<Sexp>,
  location: SourceLocation,
): CommentStmt {
  return {
    kind: "CommentStmt",
    sexps,
    location,
  }
}
