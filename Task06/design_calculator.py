#!/usr/bin/env python3
\"\"\"Simple transparent capacity/throughput calculator; edit assumptions.\"\"\"

video_count = 10_000
average_video_gb = 1.0       # decimal GB
replica_count = 2
concurrent_viewers = 20_000
bitrate_mbps = 4.0

logical_tb = video_count * average_video_gb / 1000
physical_tb = logical_tb * replica_count
egress_gbps = concurrent_viewers * bitrate_mbps / 1000
play_seconds = average_video_gb * 8_000 / bitrate_mbps

print(f"Logical origin capacity: {logical_tb:.2f} TB")
print(f"Capacity with {replica_count} copies: {physical_tb:.2f} TB (before overhead)")
print(f"Aggregate egress: {egress_gbps:.2f} Gbit/s")
print(f"Approximate playback duration per average video: {play_seconds:.1f} s")
print("Illustrative assumptions only; replace with a justified workload estimate.")
