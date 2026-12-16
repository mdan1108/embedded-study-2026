import threading, time
import can, cantools

db = cantools.database.load_file("demo.dbc")
msg = db.get_message_by_name("EngineData")

def ecm(stop_after):
    bus = can.Bus(interface="virtual", channel="xe")
    rpm, t0 = 800.0, time.time()
    while time.time() - t0 < stop_after:          # ECM gửi mỗi 10 ms
        data = msg.encode({"EngineSpeed": rpm, "CoolantTemp": 90})
        bus.send(can.Message(arbitration_id=msg.frame_id, data=data, is_extended_id=False))
        rpm = min(rpm + 25, 3000)
        time.sleep(0.010)
    bus.shutdown()                                # ECM "chết"

def abs(stop_after):
    bus = can.Bus(interface="virtual", channel="xe")
    rpm, t0 = 800.0, time.time()
    while time.time() - t0 < stop_after:          # ECM gửi mỗi 10 ms
        data = msg.encode({"EngineSpeed": rpm, "CoolantTemp": 90})
        bus.send(can.Message(arbitration_id=msg.frame_id, data=data, is_extended_id=False))
        rpm = min(rpm + 25, 3000)
        time.sleep(0.010)
    bus.shutdown() 

def tcm():
    bus = can.Bus(interface="virtual", channel="xe")
    log = can.ASCWriter("xe.asc")
    count = 0
    while True:
        m = bus.recv(timeout=0.008)               # chờ tối đa 50 ms
        if m is None:
            print(f"TCM: mat EngineData sau {count} frame -> timeout, vao safe state")
            break
        log.on_message_received(m)
        count += 1
        if count % 50 == 0:
            print("TCM:", db.decode_message(m.arbitration_id, m.data))
    log.stop(); bus.shutdown()

r = threading.Thread(target=tcm); r.start()
time.sleep(0.005)
ecm(stop_after=1.0)
r.join()