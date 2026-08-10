# jit-git Architecture

## Overview

jit-git is structured as a layered system where each component has a well-defined responsibility:

```text
┌─────────────────────────────────────────┐
│              CLI Interface               │
├─────────────────────────────────────────┤
│           Virtual Filesystem            │
│              (FUSE layer)               │
├──────────┬──────────┬───────────────────┤
│ Repository│  Content │  Fetch Scheduler  │
│ Metadata  │  Cache   │                   │
├──────────┴──────────┴───────────────────┤
│            Git Integration              │
├─────────────────────────────────────────┤
│            Network Layer                │
└─────────────────────────────────────────┘
```

## Component Details

### CLI (`src/cli/`)

Entry point and command dispatch. Handles:
- `clone` — set up a partial-clone repository
- `mount` — mount virtual filesystem
- `unmount` — teardown
- `status` — cache/mount statistics

### Git Integration (`src/git/`, `include/jitgit/git/`)

Interfaces with Git's object database:
- Repository discovery and opening
- Commit/tree traversal
- Blob hash resolution for paths
- Partial clone state detection
- Promisor remote interaction for fetching missing objects

### Repository / Metadata (`src/repository/`, `include/jitgit/repository/`)

In-memory and on-disk representation of repository state:
- Tree structure (path → blob hash mapping)
- File metadata (size, mode, timestamps)
- Materialization state tracking (which blobs are local)

### Virtual Filesystem (`src/filesystem/`, `include/jitgit/filesystem/`)

FUSE-based filesystem exposing the virtual working tree:
- Translates filesystem operations to metadata/cache lookups
- Triggers JIT fetches for missing blobs on `read()`
- Serves directory listings from tree metadata without blob fetches

### Content Cache (`src/cache/`, `include/jitgit/cache/`)

Content-addressed blob storage:
- Keyed by Git object hash (SHA-1 or SHA-256)
- Stores raw blob content
- Thread-safe concurrent access
- Eviction policy (LRU or size-based, TBD)

### Fetch Scheduler (`src/scheduler/`, `include/jitgit/scheduler/`)

Manages blob fetch requests:
- Deduplicates concurrent requests for the same blob
- Batches temporally close requests
- Adaptive batching window
- Bounded concurrency pool
- Priority support (foreground vs. prefetch)

### Network Layer (`src/network/`, `include/jitgit/network/`)

Executes blob fetches:
- Initially wraps Git's fetch mechanism
- Abstraction allows future custom transport
- Reports fetch results back to scheduler

## Data Flow

### File Read (cache miss)

```text
Application → read(path)
    → FUSE → VirtualFS::read()
        → Repository::resolve_blob_hash(path)
        → Cache::lookup(hash)
            → miss
        → Scheduler::request_blob(hash)
            → Network::fetch(hash)
        → Cache::store(hash, data)
        → return data to application
```

### File Read (cache hit)

```text
Application → read(path)
    → FUSE → VirtualFS::read()
        → Repository::resolve_blob_hash(path)
        → Cache::lookup(hash)
            → hit
        → return data to application
```

### Directory Listing

```text
Application → readdir(path)
    → FUSE → VirtualFS::readdir()
        → Repository::list_entries(path)
        → return entries (no blob fetch needed)
```

## Threading Model

- FUSE operates with multiple worker threads
- Cache must be thread-safe
- Scheduler runs its own event loop for batching
- Network operations are asynchronous
- Repository metadata access is read-only after initialization (thread-safe)

## Key Design Decisions

1. **Content-addressed cache** — mirrors Git's model; natural deduplication
2. **Adaptive scheduler** — balances latency vs. throughput automatically
3. **FUSE as initial target** — well-understood, good Linux support, userspace safety
4. **Git partial clone as mechanism** — leverages existing infrastructure
5. **Read-only MVP** — simplifies initial implementation significantly
