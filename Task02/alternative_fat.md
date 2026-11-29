# Alternative: FAT in-memory

A FAT stores the next-block relationship in a table indexed by disk block number. To reach logical block k, follow approximately k chain entries, so access is O(k) table lookups; with the FAT resident in RAM, these are memory lookups, but the corresponding data block still requires I/O. An indexed scheme can reach a block through a small fixed number of index-block reads (O(1) for a bounded tree depth), plus the data read.

For a 4 TiB disk with 4 KiB blocks there are 2^30 blocks. A FAT entry of 4 bytes per block requires 2^32 bytes = 4 GiB, before auxiliary metadata. This is a substantial RAM cost. If the FAT is damaged, many file chains may become unreadable or cross-linked; redundancy, checksums and backups are important.
