# jit-git MVP Plan

## Goal

> A developer can mount a large Git repository as a virtual filesystem, access files normally, and have missing Git blobs fetched automatically only when needed.

## Milestones

### M1 — Git Repository Discovery

- Open an existing Git repository (libgit2 or direct object parsing)
- Traverse commit history to obtain tree roots
- Walk tree objects to enumerate paths and blob hashes
- Query object database to determine blob availability (local vs. missing)

**Success criteria:** Given a partial-clone repository, enumerate all paths and report which blobs are missing.

### M2 — Git Partial Clone

- Configure and validate a partial-clone repository (`--filter=blob:none`)
- Verify tree/commit metadata is present without blobs
- Validate that promisor remote is configured for on-demand fetch
- Test single-blob fetch via Git's promisor mechanism

**Success criteria:** A repository exists locally with full tree metadata but no blob content; individual blobs can be fetched on demand.

### M3 — Read-only FUSE Filesystem

- Implement FUSE low-level operations:
  - `lookup` — resolve filename within a directory
  - `getattr` — return file attributes (size, mode, timestamps)
  - `readdir` — list directory entries
  - `open` — validate and prepare file handle
  - `read` — deliver file content
  - `release` — close file handle
- Mount and serve a tree structure from repository metadata
- Directory listings work without any blob fetches
- File stat (size) available from tree metadata

**Success criteria:** `ls -la`, `find`, and `tree` work on the mounted filesystem; file sizes are reported correctly.

### M4 — JIT Blob Fetching

- On `read()`, resolve path → blob hash
- Check local cache for blob content
- If missing, trigger synchronous fetch
- Return fetched content to the reading process
- Handle fetch failures gracefully (EIO)

**Success criteria:** `cat <file>` on a file whose blob is not local triggers a fetch and returns correct content.

### M5 — Local Cache

- Store fetched blobs on disk keyed by SHA hash
- On subsequent reads, serve from cache (no network)
- Thread-safe concurrent read/write
- Verify integrity on cache read (optional hash check)

**Success criteria:** Second read of the same file completes without network activity; cache persists across unmount/remount.

### M6 — Basic Batching Scheduler

- Queue blob fetch requests
- Deduplicate requests for the same blob hash
- After a short batching window, dispatch batch to network layer
- Adaptive window: grows under sustained burst, shrinks after idle
- Configurable maximum batch size and concurrency

**Success criteria:** A workload accessing 100 files in quick succession results in significantly fewer network round-trips than 100 individual fetches.

### M7 — Benchmark

Measure and compare:

| Metric | Git baseline | jit-git |
|--------|-------------|---------|
| Initial setup time | full clone | partial clone + mount |
| Bytes transferred (setup) | all objects | metadata only |
| First-file latency | 0 (local) | single fetch |
| 10-file workload | 0 (local) | batched fetch |
| 100-file workload | 0 (local) | batched fetch |
| Large build | 0 (local) | many batched fetches |
| Network requests | 0 | depends on scheduler |
| Cache hit rate | N/A | measured |

**Success criteria:** Documented benchmark results showing time-to-first-file advantage for partial workloads.

## Timeline Estimate

| Milestone | Estimated effort |
|-----------|-----------------|
| M1 | 1–2 weeks |
| M2 | 1 week |
| M3 | 2–3 weeks |
| M4 | 1–2 weeks |
| M5 | 1 week |
| M6 | 2 weeks |
| M7 | 1 week |

Total: ~9–12 weeks for a single developer.

## Dependencies

- libfuse3 (FUSE filesystem)
- libgit2 (Git repository access) OR direct Git subprocess invocation
- A test repository large enough to demonstrate the concept
