# Task 6 – Video-streaming storage design

## Stage 1: workload and testable targets
- Upload: each video is written once; validate and checksum on ingest.
- Playback: many sequential reads, with random seeks to arbitrary minute offsets.
- Popularity is front-loaded in week one; cache hot content.
- Example test targets (design goals, not measured claims): p95 time-to-first-byte below 1 second within a region; sustain expected peak concurrent bitrate with 30% headroom; no acknowledged upload lost after durable commit.

## Stage 2: architecture
Use a hybrid design:
1. Durable origin copies on HDD-backed object storage or a small storage cluster for economical capacity.
2. SSD/NVMe cache for popular first-week videos and metadata/indexes.
3. HTTP range requests so seeking maps to byte offsets without downloading the entire video.
4. A CDN or regional cache for geographically distributed students.
5. Use a mature filesystem such as XFS/ext4 for local cache volumes; use object storage for durable origin. Large sequential objects avoid the need to manually manage per-block allocation.

## Stage 3: decisions
- Block size: use filesystem/object-store defaults unless benchmarking demonstrates a better choice; large sequential I/O benefits from larger request sizes, while metadata/index structures remain small.
- Scheduler: for SSD/NVMe, start with the kernel's recommended `none`/`mq-deadline` policy and benchmark.
- Cache: cache the first segments of popular videos and promote hot content; enforce TTL and capacity limits.
- Replication: at least two failure-domain-separated durable copies or provider-managed multi-zone durability; choose the exact policy from recovery objectives and budget.

## Stage 4: illustrative capacity and throughput calculation
The assignment does not provide video count, average size, bitrate, concurrency or retention. State assumptions explicitly. Example assumptions for a model:
- 10,000 videos, average 1 GB decimal => 10 TB logical origin capacity.
- Two copies => 20 TB before metadata/overhead.
- 20,000 concurrent viewers at 4 Mbit/s => 80 Gbit/s aggregate egress.
- At 4 Mbit/s, one 1 GB video plays for about 2,000 seconds (33.3 minutes); use HTTP byte-range requests to fetch the segment containing the requested timestamp.
These are illustrative planning assumptions, not facts supplied by the question. Replace them with a workload estimate from the startup.

Random seek: with byte-range support and an index, the server calculates the relevant byte offset and reads a small range; it does not scan all preceding blocks. Without an index or range support, seek may require linear scanning/retrieval.

## Stage 5: simulation
Run `streaming_sim.c` to compare a simple HDD-like seek penalty model with an SSD-like model. It is a synthetic simulation only, not a benchmark of your hardware. For real measurements, use `fio` only on a safe test file and never on a device containing important data.
