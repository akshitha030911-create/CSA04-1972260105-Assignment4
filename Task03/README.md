# Task 3 – Modern file systems

## 3.1 Comparison (high-level; implementation and version matter)
| File system | Common platform | Journaling/consistency | Snapshots | Checksums | Copy-on-write |
|---|---|---|---|---|---|
| FAT32 | Removable media, broad compatibility | No journal | No native snapshots | No end-to-end data checksums | No |
| NTFS | Windows | Metadata journaling via `$LogFile` | Volume Shadow Copy is OS/service support, not a basic filesystem snapshot feature | Metadata integrity features; not general end-to-end file-data checksums | No general CoW |
| ext4 | Linux | Journal; ordered is common default | No native filesystem snapshots | Metadata checksums in supported configurations; not general data checksums | No |
| XFS | Linux | Metadata journaling/log | No native snapshots by itself | Metadata checksums/CRC support | No |
| Btrfs | Linux | CoW transactions | Yes | Data and metadata checksums | Yes |
| ZFS | OpenZFS | Transactional CoW | Yes | End-to-end checksums | Yes |
| APFS | Apple platforms | CoW/transactional design | Yes | Metadata integrity; not general user-data checksums | Yes |

Maximum file/volume sizes vary by implementation, format version and operating system. Do not state one universal number without naming the version and platform. FAT32's individual file limit is 4 GiB minus 1 byte.

## 3.2 Power failure, journaling and CoW
A power loss during an update can leave metadata partially updated. A journal records intended metadata changes so recovery can replay or roll back a transaction. ext4 modes:
- `data=journal`: file data and metadata are journaled; strongest ordering but more write overhead.
- `data=ordered`: metadata is journaled and associated data blocks are written before metadata commit; common balance.
- `data=writeback`: metadata is journaled but data ordering is not guaranteed; faster in some cases, with weaker post-crash data guarantees.
Copy-on-write writes changed blocks elsewhere and atomically switches metadata references after a consistent new tree is ready. This protects structural consistency, but does not replace backups.

## 3.3 Device choices
- Pen drive shared between Windows and Linux: exFAT for modern large files and broad support; FAT32 only when legacy compatibility is required and the 4 GiB file limit is acceptable.
- Linux database server: ext4 or XFS are mature choices; benchmark with the database's sync/write pattern and use a supported, tested configuration.
- Laptop: use the operating system's native default (NTFS on Windows, APFS on macOS, ext4/Btrfs on Linux) for integration and recovery tooling.
- Backup server needing snapshots: ZFS or Btrfs, with checksums and snapshot/replication policy; snapshots are not a substitute for off-site backups.

## 3.4 Inspect a real filesystem
Run on your own Linux machine; some commands require sudo and `tune2fs` applies to ext filesystems:
```bash
stat .
df -i .
ls -i .
findmnt -no SOURCE,FSTYPE,TARGET .
sudo tune2fs -l /dev/DEVICE | grep -E 'Block size|Free blocks|Inode count|Free inodes'
# Alternative:
sudo dumpe2fs -h /dev/DEVICE 2>/dev/null | grep -E 'Block size|Free blocks|Inode count|Free inodes'
```
Replace `/dev/DEVICE` with the actual ext filesystem device shown by `findmnt`. Save your actual output and do not use another machine's values.
