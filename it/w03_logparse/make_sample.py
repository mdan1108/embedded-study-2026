"""Sinh file log CAN mau dang ASC (giong file xe.asc cua Automotive W02), co cai san 1 lan mat tin hieu."""
import random

random.seed(3)
lines = ["date Fri Dec 11 08:00:00.000 2026", "base hex  timestamps absolute", "Begin Triggerblock"]
events = []
t = 0.0
rpm = 800.0
while t < 1.0:
    if not (0.500 <= t < 0.560):                      # ECM im lang 60 ms
        raw = int(rpm / 0.25)
        data = [raw & 0xFF, raw >> 8, 0x82, 0, 0, 0, 0, 0]
        events.append((t, "100", data))
        rpm = min(rpm + 25, 3000)
    t += 0.010 + random.uniform(-0.0003, 0.0005)
t = 0.002
while t < 1.0:
    events.append((t, "200", [0x12, 0x34]))
    t += 0.020 + random.uniform(-0.0003, 0.0005)
events.sort()
for ts, cid, data in events:
    lines.append(f" {ts:.6f} 1  {cid:<15} Rx   d {len(data)} " + " ".join(f"{b:02X}" for b in data))
lines.insert(60, " 0.512345 1  Rx   d 8 hong")                 # mot dong hong
lines.append("End TriggerBlock")
open("sample.asc", "w").write("\n".join(lines) + "\n")
print(len(events), "frame")
