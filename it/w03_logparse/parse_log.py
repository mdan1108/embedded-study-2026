"""Doc file log CAN dang ASC, thong ke chu ky tung ID, tim cho mat tin hieu, ghi bao cao CSV."""
import csv
import sys

def parse_line(line):
    """Tra ve (thoi_gian, id, du_lieu) hoac None neu khong phai dong frame."""
    parts = line.split()
    if len(parts) < 6 or parts[3] not in ("Rx", "Tx") or parts[4] != "d":
        return None
    try:
        ts = float(parts[0])
        can_id = int(parts[2], 16)
        dlc = int(parts[5])
        data = [int(b, 16) for b in parts[6:6 + dlc]]
    except ValueError:
        return None
    if len(data) != dlc:
        return None
    return ts, can_id, data

def engine_speed(data):
    """EngineSpeed (rpm) cua 0x100: 2 byte dau, Intel (byte thap truoc), he so 0.25."""
    return (data[0] | (data[1] << 8)) * 0.25

def main(path, gap_factor=3.0):
    times = {}                      # id -> danh sach thoi diem
    rpm = []                        # EngineSpeed cua tung frame 0x100
    bad = 0
    with open(path, encoding="utf-8", errors="replace") as f:
        for lineno, line in enumerate(f, start=1):
            line = line.strip()
            if not line or not line[0].isdigit():
                continue            # bo dong tieu de, dong trong
            frame = parse_line(line)
            if frame is None:
                bad += 1
                print(f"Bo qua dong {lineno}: {line}")
                continue
            ts, can_id, data = frame
            times.setdefault(can_id, []).append(ts)
            if can_id == 0x100 and len(data) >= 2:
                rpm.append(engine_speed(data))

    rows = []
    for can_id in sorted(times):
        t = times[can_id]
        dt = [(b - a) * 1000 for a, b in zip(t, t[1:])]
        dt_sorted = sorted(dt)
        typical = dt_sorted[len(dt_sorted) // 2]          # trung vi: khong bi lech boi cho mat
        gaps = [(round(t[i] * 1000, 1), round(d, 1)) for i, d in enumerate(dt) if d > gap_factor * typical]
        rows.append({
            "id": f"0x{can_id:03X}", "so_frame": len(t),
            "chu_ky_trung_vi_ms": round(typical, 2),
            "min_ms": round(min(dt), 2), "max_ms": round(max(dt), 2),
            "so_lan_mat": len(gaps),
            "chi_tiet_mat": "; ".join(f"sau {a} ms im {d} ms" for a, d in gaps),
            "rpm_max": max(rpm) if can_id == 0x100 and rpm else "",
        })

    with open("report.csv", "w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
        w.writeheader()
        w.writerows(rows)

    for r in rows:
        print(r)
    if rpm:
        print(f"EngineSpeed: {len(rpm)} frame, nho nhat {min(rpm):g} rpm, lon nhat {max(rpm):g} rpm")
    print(f"Dong hong: {bad}. Da ghi report.csv")

if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "sample.asc")
