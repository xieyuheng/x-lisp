import { readFileSync, writeFileSync } from "node:fs"
import { relative, dirname, sep } from "node:path"
import { setTimeout as sleep } from "node:timers/promises"
import { fileURLToPath } from "node:url"

const scriptDir = dirname(fileURLToPath(import.meta.url))
const pkgDir = dirname(scriptDir)
const projectRoot = dirname(dirname(pkgDir))

function normalizePath(path) {
  return path.replace(/\\\\/g, "\\").replace(/\\/g, "/")
}

const projectRootNormalized = normalizePath(projectRoot)
const transientWriteErrors = new Set(["EBUSY", "EPERM", "EACCES", "UNKNOWN"])

async function writeFileWithRetry(filepath, content, attempts = 10) {
  for (let attempt = 1; ; attempt += 1) {
    try {
      writeFileSync(filepath, content)
      return
    } catch (error) {
      if (attempt >= attempts || !transientWriteErrors.has(error.code)) throw error
      await sleep(attempt * 100)
    }
  }
}

for (const filepath of process.argv.slice(2)) {
  let content = readFileSync(filepath, "utf-8")
  content = content.replace(/"((?:\/|[A-Za-z]:[\\/])[^"]*)"/g, (_, rawPath) => {
    const normalized = normalizePath(rawPath)
    if (!normalized.startsWith(projectRootNormalized)) return `"${rawPath}"`
    const rel = relative(pkgDir, normalized).replaceAll(sep, "/")
    return `"${rel}"`
  })
  await writeFileWithRetry(filepath, content)
}
