import can
t = [m.timestamp for m in can.ASCReader("xe.asc") if m.arbitration_id == 0x100]
dt = [(b - a) * 1000 for a, b in zip(t, t[1:])]
print(f"{len(t)} frame, chu ky trung binh {sum(dt)/len(dt):.1f} ms, lon nhat {max(dt):.1f} ms")