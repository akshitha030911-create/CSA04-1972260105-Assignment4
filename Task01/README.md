# Task 1 – File-system design review

## 1.1 Weaknesses in the proposal
1. A flat namespace creates filename collisions when students choose the same name.
2. A directory with 12,000 entries makes manual navigation and administration harder; indexed directory implementations may avoid a simple linear scan, but the proposal gives no indexing or naming scheme.
3. Contiguous allocation makes file growth difficult: adjacent free blocks may not exist, and relocation/compaction can be expensive.
4. No access control exposes private student work to other users and permits accidental or malicious modification.
5. Backups and recovery are difficult to scope because ownership and directory boundaries are unclear.
6. Group-project sharing is awkward: copying files creates duplicates and version conflicts.
7. There is no clear quota, audit trail, retention policy or ownership metadata.

## 1.2 Improved organisation
Use a tree with controlled shared-project areas:
```text
/srv/students/
  /2026/
    /<register-number>/
      /Documents/
      /Assignments/
      /Projects/
/srv/projects/
  /<course-code>/
    /<project-id>/
```
Use stable identifiers in directory names and human-readable filenames inside them, e.g. `OS_Assignment4_Report.pdf`. Store owner, group, size, timestamps, file type, checksum and ACL/security labels as metadata. Give each student a private home directory (owner read/write/execute; no access for others). Give project groups a shared directory with group read/write permissions or explicit ACL entries. Use a shared project directory or controlled links rather than duplicate copies. Apply quotas, snapshots/backups, audit logging and tested restore procedures.

## 1.3 Design defence (under 100 words)
Each student receives a private directory identified by register number, so names cannot collide and access is controlled by ownership and permissions. Project folders are separate shared locations with group membership or ACLs granting only approved collaborators access. This keeps personal files private while allowing deliberate collaboration. Metadata, quotas, audit logs and backups improve administration and recovery.

## Cloud alternative
A managed cloud drive offers authenticated search, metadata indexing, sharing links, version history and geographically distributed access. Finding a file can be efficient when names/metadata are indexed, while opening time depends on network latency, file size, authentication and cache state. Storage may include version history, recycle-bin retention and provider-side redundancy; the exact physical-copy count is generally abstracted and cannot be inferred from the user-visible quota. The college retains policy control through identity federation, sharing restrictions, retention rules, audit logs and data-loss-prevention settings, but has less direct control over physical media and provider operations. Compare subscription, egress, backup/export and administration costs before choosing.
