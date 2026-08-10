# jit-git

**An experimental Git-aware JIT materialized working tree for large monorepos.**

---

## What is jit-git?

Large monorepos present a fundamental scaling challenge: even when a developer needs only a small fraction of the repository, traditional Git workflows transfer and materialize far more data than necessary.

### Traditional workflow

```text
git pull
    ↓
fetch objects
    ↓
materialize changed files
    ↓
update working tree
```

Even if the developer only touches a handful of files in a repository containing millions, significant data must be transferred and written to disk.

### The jit-git approach

jit-git makes the working tree **logically complete but physically lazy**.

```text
Repository:

10 GB / millions of files

jit-git pull

Metadata:
    downloaded

File contents:
    mostly not downloaded

Developer accesses:

src/service/foo.cpp
        ↓
    fetch blob
        ↓
    serve file
```

The working tree *appears* to contain every file, but blob contents are fetched only when a process actually reads a file.

### This is NOT sparse checkout

Sparse checkout says:

> This part of the repository is not part of my working tree.

jit-git says:

> This part is part of my working tree, but its contents have not yet been materialized.

The distinction is critical: tools that enumerate files (e.g., `find`, `ls`, IDEs) see a complete tree. Only actual content reads trigger network fetches.

---

## Git Integration

jit-git is designed to work **with Git**, not replace it. Git remains responsible for:

- Version control, commits, branches, history
- Content-addressed object storage
- Trees and blob identification
- Partial clone and promisor remote mechanisms

### Content-addressed objects

Git's object model provides the foundation:

- **Commits** — snapshots with parent references
- **Trees** — directory listings mapping names to blob/tree hashes
- **Blobs** — file contents identified by SHA hash

### Partial clone and promisor remotes

Git's partial clone (`--filter=blob:none`) and promisor remote functionality allow a repository to exist locally with metadata (commits, trees) present but blob objects missing. jit-git leverages this as the underlying mechanism for missing objects.

### Conceptual architecture

```text
Git repository
      │
      ▼
Partial clone / promisor remote
      │
      ├── commit/tree metadata
      │
      └── missing blobs
                │
                ▼
          jit-git filesystem
                │
          file accessed
                │
                ▼
          fetch missing blob
```

### Scope disclaimer

jit-git is initially an experiment/prototype. It does not claim compatibility with every Git operation. The goal is to validate the core JIT materialization concept before pursuing broader integration.

---

## Core Architecture

### Git Integration Layer

Responsible for interacting with Git repositories and identifying required objects.

- Parse and traverse commit/tree objects
- Identify blob hashes for paths
- Determine blob availability (local vs. missing)
- Interface with Git's partial clone / promisor remote mechanisms

### Repository / Metadata Layer

Maintains knowledge of:

- Commits and their tree roots
- Tree structures (paths, modes, blob hashes)
- File metadata (size, permissions)
- Blob materialization state (cached locally or missing)

### Virtual Filesystem

Initially targets **Linux/FUSE**.

Exposes a working tree that appears complete even when many file contents are not locally present.

```text
Application
     │
     ▼
   FUSE
     │
     ▼
jit-git filesystem
     │
     ├── metadata lookup
     │
     ├── local cache lookup
     │
     └── fetch missing blob
```

Required FUSE operations (initial):

- `lookup` — resolve path to inode/metadata
- `getattr` — return file attributes
- `readdir` — list directory contents
- `open` — prepare file for reading
- `read` — serve file content (triggering fetch if needed)
- `release` — close file handle

### Content Cache

Content-addressed local cache keyed by Git blob hash.

```text
blob hash ABC123
        ↓
local cache
        ↓
serve without network
```

Properties:

- Keyed by blob SHA (content-addressed, deduplication-free)
- Persistent across mounts
- Allows eviction under memory/disk pressure
- Supports concurrent readers

### Fetch Scheduler

Responsible for efficient blob retrieval:

- **Request deduplication** — multiple concurrent reads of the same blob result in one fetch
- **Batching** — closely-spaced requests are grouped
- **Bounded concurrency** — limit parallel network operations
- **Adaptive batching window** — adjusts to access patterns

#### Adaptive batching strategy

```text
request A
    ↓
small batching window
    ↓
request B arrives
    ↓
batch A+B

continued request bursts
    ↓
increase batching window

1ms → 2ms → 4ms → 8ms → ...
                     ↓
                  max bound
```

The scheduler balances:

- **Latency** for isolated file accesses (single-file open should be fast)
- **Throughput** for bursts such as builds (batch hundreds of fetches)

### Network Layer

Initially communicates with Git's remote/object mechanisms rather than a custom protocol.

- Uses Git's pack protocol for fetching missing objects
- Interfaces with promisor remotes
- Abstraction layer allows future replacement with optimized batch transport

---

## MVP

The MVP demonstrates:

> A developer can mount a large Git repository as a virtual filesystem, access files normally, and have missing Git blobs fetched automatically only when needed.

### MVP Milestones

#### M1 — Git Repository Discovery

- Open an existing Git repository
- Inspect commit/tree metadata
- Identify blob hashes for any path
- Detect whether required blobs are locally available

#### M2 — Git Partial Clone

- Use Git's existing partial clone/promisor mechanisms
- Repository contains metadata without all blobs being locally present
- Validate that tree traversal works with missing blobs

#### M3 — Read-only FUSE Filesystem

Implement a read-only virtual filesystem with:

- `lookup` — path resolution
- `getattr` — file attributes from tree metadata
- `readdir` — directory listing from tree objects
- `open` — file handle management
- `read` — content delivery (from cache or fetch)
- `release` — cleanup

The filesystem exposes repository metadata even when blobs are missing.

#### M4 — JIT Blob Fetching

When a file is read:

```text
cat src/foo.cpp
      ↓
lookup foo.cpp
      ↓
find blob hash
      ↓
is blob cached?
   ┌──┴──┐
  yes    no
   │      │
   │      ▼
   │    fetch
   │      │
   └──────┘
      ↓
return contents
```

Initially fetch the entire blob (no range/partial fetching).

#### M5 — Local Cache

- Cache fetched blobs by content hash (SHA)
- Repeated accesses must not trigger additional network requests
- Persistent storage on local filesystem
- Thread-safe concurrent access

#### M6 — Basic Batching Scheduler

Batch multiple blob requests that arrive close together:

- Deduplication of in-flight requests
- Bounded concurrency (configurable max parallel fetches)
- Adaptive batching window (grows under burst, shrinks under isolation)
- Maximum batch size limit

#### M7 — Benchmark

Compare normal Git/partial clone behavior against jit-git. Measure:

| Metric | Description |
|--------|-------------|
| Initial clone/pull latency | Time to obtain metadata |
| Bytes transferred | Network usage |
| Number of network requests | Request efficiency |
| First-file access latency | Time to read one file after mount |
| 10-file workload | Simulated small edit session |
| 100-file workload | Simulated moderate session |
| Large build workload | Full compilation scenario |
| Cache hit rate | Effectiveness of local cache |

---

## Out of Scope for MVP

The following are explicitly **not** part of the initial MVP:

- **Windows support** — Linux/FUSE only initially
- **macOS support** — Linux/FUSE only initially
- **Writable filesystem** — read-only for MVP
- **Git merge/rebase integration** — no write-path Git operations
- **Full Git command compatibility** — limited to clone/metadata operations
- **Range/blob partial fetching** — entire blobs fetched
- **Predictive prefetching** — no access-pattern prediction
- **Anonymous telemetry** — no data collection
- **ML-based access prediction** — no machine learning
- **Custom Git server** — use standard Git remotes
- **Custom version-control protocol** — Git only
- **Distributed cache** — local cache only
- **Compression/delta-transfer optimization** — rely on Git's pack protocol

These may be explored after the core JIT materialization concept is validated.

---

## Future Work

### Writable Filesystem

```text
remote blob
    ↓
JIT fetch
    ↓
materialize
    ↓
modify
    ↓
dirty working tree
```

Support local modifications that integrate with Git's index for staging and committing.

### Adaptive Prefetching

Track file access relationships:

```text
A → B 92%
A → C 87%
A → D 15%
```

Accessing A triggers prefetching of B and C (high correlation), but not D (low correlation).

### Access Graph

Represent file access patterns as a directed graph. Investigate whether build/editor/test workloads exhibit stable locality that can be exploited for prefetching.

### Better Git Integration

Deeper integration with:

- Git index (status, staging)
- Git checkout (branch switching)
- Git status / diff (working tree comparison)
- Partial clone filter refinement
- Promisor remote negotiation

### Cross-platform Filesystem Support

- **Linux** — FUSE (initial target)
- **macOS** — macFUSE or FileProvider API
- **Windows** — ProjFS (Windows Projected File System)

---

## Benchmark Philosophy

jit-git is **not expected to beat Git for workloads that access the entire repository**.

The intended advantage:

```text
Developer needs small subset
        ↓
jit-git transfers small subset
        ↓
lower time-to-first-use
```

Versus:

```text
Full repository build
        ↓
most/all files accessed
        ↓
Git's local disk access may win
```

The key metric is:

> **Time and bytes required before a developer can begin useful work.**

jit-git wins when:
- The repository is large
- The developer's immediate working set is small
- Network bandwidth is limited relative to repository size
- Time-to-first-file matters more than total-transfer-time

---

## Example Workflow

```bash
# Clone repository metadata (trees/commits, not blobs)
jit-git clone <git-repository>

# Mount virtual working tree
jit-git mount ./repo ./workspace

cd ./workspace

# Metadata lookup only — no blob fetches
ls services/

# Causes JIT fetch of a single blob
cat services/payments/main.cpp

# Causes multiple accesses → batching scheduler kicks in
./build.sh
```

> **Note:** These commands are aspirational MVP interface examples, not implemented functionality.

---

## Technical Principles

1. **Git remains the source of truth.** jit-git never replaces Git's role in version control.
2. **Metadata should be cheap to obtain.** Tree/commit information is always available locally.
3. **Content should be fetched lazily.** Blob data is transferred only on access.
4. **The virtual filesystem should appear complete.** All paths are visible; only reads trigger fetches.
5. **Repeated content requests should be served from a content-addressed cache.** No redundant fetches.
6. **Bursty access should be batched.** Builds and similar workloads benefit from request coalescing.
7. **Isolated accesses should remain low latency.** Single-file access should not wait for batch windows.
8. **The system should degrade gracefully toward normal Git performance** as more of the repository is materialized.
9. **Benchmarks should drive scheduler/prefetch optimizations.** Measure before optimizing.
10. **Do not optimize predictive prefetching before proving basic JIT materialization works.**

---

## Building

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

Requirements:
- C++20 compiler (GCC 11+, Clang 14+)
- CMake 3.20+

Runtime dependencies (not needed for skeleton build):
- libfuse3 (Linux FUSE filesystem)
- libgit2 (Git repository access)

---

## Project Structure

```text
jit-git/
├── CMakeLists.txt          # Top-level build configuration
├── README.md               # This file
├── LICENSE                  # MIT License
├── .gitignore
│
├── docs/
│   ├── architecture.md     # Detailed architecture documentation
│   └── mvp.md              # MVP plan and milestones
│
├── include/jitgit/         # Public headers
│   ├── repository/         # Repository/metadata layer
│   ├── filesystem/         # Virtual filesystem (FUSE)
│   ├── scheduler/          # Fetch batching scheduler
│   ├── git/                # Git integration
│   ├── cache/              # Content cache
│   └── network/            # Network/fetch layer
│
├── src/                    # Implementation
│   ├── cli/                # Command-line interface
│   ├── repository/
│   ├── filesystem/
│   ├── scheduler/
│   ├── git/
│   ├── cache/
│   └── network/
│
├── tests/                  # Unit and integration tests
│   ├── repository/
│   ├── scheduler/
│   ├── cache/
│   └── filesystem/
│
├── benchmarks/             # Performance benchmarks
│
└── examples/               # Usage examples
```

---

## Current Status

> **Early prototype — architecture/scaffolding phase.**
>
> jit-git is currently an experimental project investigating JIT materialization of Git working trees for large monorepos. The current repository contains the initial architecture and MVP plan; implementation has not yet begun.
>
> No functionality is implemented. The repository contains only the project skeleton, build configuration, and documentation.

---

## License

MIT — see [LICENSE](LICENSE).
