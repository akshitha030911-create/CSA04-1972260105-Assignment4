# Task 2 – Workload and allocation methods

## 2.1 Operations
- Continuous append/write while each of 32 cameras records: frequent sequential writes.
- Playback/review from start to end: frequent sequential reads.
- Searching by timestamp: occasional direct/seeking reads, ideally supported by a time-to-file index.
- Deletion after 30 days: periodic unlink/free-space operations.
- Metadata updates: create, extend, close, rotate and delete files.

## 2.2 Allocation comparison
| Method | Sequential access | Direct access | Growth | Fragmentation/reliability |
|---|---|---|---|---|
| Contiguous | Excellent | Excellent (block arithmetic) | Poor if adjacent space unavailable | External fragmentation; extent relocation may be needed |
| Linked | Good in order | Poor: follow links | Easy to grow | No external fragmentation; pointer corruption can lose remainder |
| FAT | Sequential traversal follows in-memory FAT entries | O(k) chain traversal for block k, though FAT caching helps | Easy to grow | FAT is a central metadata structure; damage can affect many chains |
| Indexed | Good | Efficient via index lookup | Easy until index capacity reached | Index-block overhead; index corruption affects file mapping |

For a recorder with continuous growth and timestamp seeks, extent-based or indexed allocation with a separate time index is generally preferable to a single fixed contiguous run. A production design may use large sequential segment files and an index mapping timestamps to byte offsets.

## 2.3 Calculations (state assumptions)
Assume 1 GiB = 2^30 bytes and 1 KiB = 2^10 bytes:
- 4 GiB / 4 KiB = 1,048,576 data blocks.
- Contiguous: after locating the extent, the last block is reached by direct arithmetic; one data-block read is needed to read it (metadata lookup is additional and not counted).
- Linked: worst-case traversal to the last block follows 1,048,575 links; if every link requires a separate uncached block read, approximately 1,048,575 metadata/data-block reads precede reading the last block. Some teaching conventions count 1,048,576 block reads including the last block.
- Indexed: read the index block(s) needed to obtain the last block address, then read the data block. For a single-level index with enough entries this is 2 reads; for multi-level indexing add the index levels. This is not a single universal number without specifying index layout.

For 4-byte addresses and 4 KiB blocks, pointers per indirect block = 4096/4 = 1024.
Maximum addressable data blocks:
`12 + 1024 + 1024^2 + 1024^3`.
Maximum file size:
`(12 + 1024 + 1024^2 + 1024^3) * 4096 = 4,402,345,721,856 bytes` (about 4.004 TiB using binary units). This theoretical result assumes all indirect blocks can be allocated and ignores filesystem limits/metadata overhead.

## 2.4 Free-space management
- Bit vector: one bit per disk block; compact and supports finding runs, but scanning can be costly without summaries.
- Linked free list: simple and little bitmap memory, but poor for finding large runs and requires traversal.
- Grouping: stores addresses of many free blocks in one free block; improves batch allocation.
- Counting: stores start block plus run length; efficient for contiguous free extents.

For 4 TiB with 4 KiB blocks: 4 TiB / 4 KiB = 2^30 blocks; bitmap = 2^30 bits = 2^27 bytes = 128 MiB. For decimal 4 TB, the answer differs; state which TB convention is used.

## Why E cannot fit contiguously
After releasing B and D, 21 blocks are free in total, but the largest free run is only 9 blocks (blocks 19–27); therefore a 10-block contiguous extent does not exist. Indexed allocation uses one index block plus 10 data blocks that may be scattered, so it can allocate the file despite external fragmentation.
