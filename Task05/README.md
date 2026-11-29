# Task 5 – Distributed and cloud-based storage

## 5.1 Comparison
| Option | Consistency | Availability/performance | Cost and use |
|---|---|---|---|
| NFS | Server-mediated filesystem semantics; behaviour depends on protocol/version/cache settings | Simple LAN access; central server/network can bottleneck | Low operational complexity for a campus LAN, but server/storage redundancy is required |
| HDFS | Designed for large distributed files and throughput; not a general low-latency POSIX home-directory replacement | Replication and data locality support resilience and batch workloads | Cluster operations and replicated capacity cost |
| CephFS / Ceph | Distributed filesystem with configurable replication/placement and strong filesystem semantics | Scales across nodes; performance depends on cluster/network and configuration | More operational complexity; flexible scale-out |
| Object storage (S3/GCS) | Object API; consistency guarantees depend on provider/service | Highly durable and broadly accessible; latency and egress vary | Pay for capacity, requests and transfer; good for unstructured objects/backups |

## 5.2 Replication and consistency
Three replicas can tolerate loss of one or more copies depending on placement and failure domain, while consuming roughly three times raw data capacity before overhead. Replication improves availability and durability but is not a backup against accidental deletion or malicious overwrite if changes are replicated immediately. Strong consistency makes a successful write visible to subsequent reads according to the service's guarantee, often with coordination cost. Eventual consistency may improve availability/latency in some designs but readers can temporarily observe stale data.

## 5.3 Device management
Device drivers translate OS requests into device-specific operations. Buffering smooths producer/consumer speed differences; caching keeps frequently accessed blocks in faster memory; spooling queues work for devices that process requests serially; the block-device interface exposes storage as addressable fixed-size blocks and lets the OS schedule I/O. The OS also handles interrupts, DMA, error reporting, request merging and access permissions.

## Alternative: one NFS server
A single NFS server stores one primary copy (plus any separately configured backups), so raw capacity is lower than a three-replica cluster. As users increase, network, CPU, metadata and disk I/O can saturate, increasing read/write latency. A single server is a single point of failure unless paired with failover and replicated storage. A distributed system spreads load and failure risk but consumes more capacity and operational effort.
