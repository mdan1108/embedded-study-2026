"""
osek_sim.py - mo phong mot nhan OSEK/AUTOSAR OS rat nho, chay tung tick 1 ms.

Muc dich: thay bang mat cach OS chon task, cach alarm kich task theo chu ky,
va vi sao OSEK dung priority ceiling cho resource.
Khong phai OS that: moi "lenh" cua task ton dung 1 tick, khong co ngat that.

Chay:  python osek_sim.py          (ca 4 kich ban)
       python osek_sim.py 3        (chi kich ban 3)
"""
import sys

SUSPENDED, READY, RUNNING, WAITING = "SUSPENDED", "READY", "RUNNING", "WAITING"


class Task:
    def __init__(self, name, prio, steps, max_act=1, extended=False, autostart=False):
        self.name = name            # 1 chu cai, de ve bieu do
        self.prio = prio            # so LON = uu tien CAO (giong OSEK)
        self.steps = steps          # danh sach lenh, xem Os.step()
        self.max_act = max_act      # so lan kich hoat duoc xep hang (basic task)
        self.extended = extended    # extended task moi duoc WaitEvent
        self.autostart = autostart
        self.state = SUSPENDED
        self.pc = 0                 # lenh dang chay
        self.left = 0               # so tick con lai cua lenh "run"
        self.pending = 0            # so lan kich hoat dang cho
        self.events = 0             # event da duoc set
        self.wait_mask = 0
        self.cur_prio = prio        # uu tien hien tai (bi nang khi giu resource)
        self.held = []              # resource dang giu
        self.act_time = []          # thoi diem kich hoat, de tinh response time
        self.resp = []              # response time moi lan chay xong


class Resource:
    def __init__(self, name, ceiling):
        self.name = name
        self.ceiling = ceiling      # = uu tien cao nhat trong cac task dung no
        self.owner = None


class Alarm:
    def __init__(self, name, task, offset, cycle):
        self.name, self.task, self.offset, self.cycle = name, task, offset, cycle


class Os:
    def __init__(self, tasks, resources=(), alarms=(), use_ceiling=True):
        self.tasks = {t.name: t for t in tasks}
        self.res = {r.name: r for r in resources}
        self.alarms = list(alarms)
        self.use_ceiling = use_ceiling   # False = mutex thuong, de so sanh
        self.t = 0
        self.ready_order = []            # thu tu vao READY, cung uu tien thi FIFO
        self.chart = []                  # 1 ky tu moi tick
        self.log = []
        self.errors = []

    # ---------- dich vu OS ----------
    def ActivateTask(self, name):
        t = self.tasks[name]
        if t.state == SUSPENDED:
            t.state, t.pc, t.left, t.events = READY, 0, 0, 0
            t.act_time.append(self.t)
            self.ready_order.append(t)
            return "E_OK"
        if t.pending + 1 < t.max_act:
            t.pending += 1
            t.act_time.append(self.t)
            return "E_OK"
        self.errors.append((self.t, name, "E_OS_LIMIT"))
        self.log.append(f"t={self.t:3d}  ActivateTask({name}) -> E_OS_LIMIT (task chua chay xong lan truoc)")
        return "E_OS_LIMIT"

    def _terminate(self, t):
        if t.held:
            self.errors.append((self.t, t.name, "E_OS_RESOURCE"))
        t.resp.append(self.t - t.act_time.pop(0))   # self.t = cuoi tick vua chay
        if t.pending > 0:
            t.pending -= 1
            t.state, t.pc, t.left = READY, 0, 0
            self.ready_order.append(t)
        else:
            t.state = SUSPENDED
            t.pc = 0

    # ---------- bo lap lich ----------
    def _pick(self):
        cand = [x for x in self.ready_order if x.state in (READY, RUNNING)]
        if not cand:
            return None
        best = max(x.cur_prio for x in cand)
        # task dang RUNNING cung uu tien thi giu CPU (khong chia thoi gian)
        for x in cand:
            if x.cur_prio == best and x.state == RUNNING:
                return x
        return next(x for x in cand if x.cur_prio == best)

    def step(self):
        for a in self.alarms:                       # 1. counter tang, alarm het han?
            if self.t >= a.offset and (self.t - a.offset) % a.cycle == 0:
                self.ActivateTask(a.task)
        cur = None
        for _ in range(20):                         # 2. chon task uu tien cao nhat
            cur = self._pick()
            if cur is None:
                break
            self._zero_ops(cur)                     # cac lenh khong ton thoi gian
            if self._pick() is cur and cur.steps[cur.pc][0] == "run":
                break                               # task nay dung CPU trong tick nay
        for x in self.tasks.values():
            if x.state == RUNNING and x is not cur:
                x.state = READY                     # bi cat ngang (preempted)
        if cur is None:
            self.chart.append(".")                  # idle
            self.t += 1
            return
        cur.state = RUNNING
        self.chart.append(cur.name)
        if cur.left == 0:                           # 3. chay 1 tick cua lenh "run"
            cur.left = cur.steps[cur.pc][1]
        cur.left -= 1
        if cur.left == 0:
            cur.pc += 1
            self.t += 1                             # lenh tiep theo xay ra o cuoi tick
            self._zero_ops(cur)
            return
        self.t += 1

    def _zero_ops(self, t):
        """Chay cac lenh khong ton thoi gian cho toi lenh "run", hoac toi khi task cho/ket thuc."""
        while t.state in (READY, RUNNING):
            op = t.steps[t.pc]
            kind = op[0]
            if kind == "run":
                return
            if kind == "get":
                r = self.res[op[1]]
                if r.owner is None:
                    r.owner = t
                    t.held.append(r)
                    if self.use_ceiling:
                        t.cur_prio = max(t.cur_prio, r.ceiling)
                    t.pc += 1
                    continue
                # chi xay ra khi KHONG dung ceiling: task phai cho
                t.state = WAITING
                t.wait_res = r
                self.log.append(f"t={self.t:3d}  {t.name} cho resource {r.name} (dang do {r.owner.name} giu)")
                return
            if kind == "rel":
                r = self.res[op[1]]
                r.owner = None
                t.held.remove(r)
                t.cur_prio = max([t.prio] + [x.ceiling for x in t.held]) if self.use_ceiling else t.prio
                for w in self.tasks.values():       # danh thuc task cho resource nay
                    if w.state == WAITING and getattr(w, "wait_res", None) is r:
                        w.state, w.wait_res = READY, None
                t.pc += 1
                continue
            if kind == "act":
                self.ActivateTask(op[1])
                t.pc += 1
                continue
            if kind == "set":                       # SetEvent(task, mask)
                w = self.tasks[op[1]]
                w.events |= op[2]
                if w.state == WAITING and (w.events & w.wait_mask):
                    w.state = READY
                t.pc += 1
                continue
            if kind == "wait":                      # WaitEvent(mask)
                if not t.extended:
                    self.errors.append((self.t, t.name, "E_OS_ACCESS"))
                    t.pc += 1
                    continue
                if t.events & op[1]:
                    t.events &= ~op[1]              # ClearEvent
                    t.pc += 1
                    continue
                t.state, t.wait_mask = WAITING, op[1]
                return
            if kind == "loop":                      # extended task chay vong lai
                t.pc = op[1]
                continue
            if kind == "end":                       # TerminateTask()
                self._terminate(t)
                return
            raise ValueError(kind)

    def run(self, ticks):
        for t in self.tasks.values():
            if t.autostart:
                self.ActivateTask(t.name)
        for _ in range(ticks):
            self.step()
        return "".join(self.chart)


def show(title, os_, chart):
    print("=" * 70)
    print(title)
    print("tick : " + "".join(str(i % 10) for i in range(len(chart))))
    print("CPU  : " + chart)
    for name, t in os_.tasks.items():
        row = "".join(c if c == name else " " for c in chart)
        print(f"{name}    : {row}")
    for line in os_.log:
        print(line)
    for name, t in os_.tasks.items():
        if t.resp:
            print(f"  {name}: uu tien {t.prio}, so lan xong {len(t.resp)}, response time max {max(t.resp)} ms")


def scenario1():
    """Ba task chu ky bang alarm, lap lich uu tien co cat ngang (full preemptive)."""
    tasks = [
        Task("A", 3, [("run", 1), ("end",)]),          # 5 ms, chay 1 ms, uu tien cao nhat
        Task("B", 2, [("run", 3), ("end",)]),          # 10 ms, chay 3 ms
        Task("C", 1, [("run", 6), ("end",)]),          # 20 ms, chay 6 ms
    ]
    alarms = [Alarm("Alarm_5ms", "A", 0, 5), Alarm("Alarm_10ms", "B", 0, 10), Alarm("Alarm_20ms", "C", 0, 20)]
    os_ = Os(tasks, alarms=alarms)
    chart = os_.run(40)
    show("Kich ban 1: 3 task chu ky 5, 10, 20 ms (rate monotonic: chu ky ngan = uu tien cao)", os_, chart)
    busy = sum(1 for c in chart if c != ".")
    u = sum(os_.tasks[a.task].steps[0][1] / a.cycle for a in alarms)   # tong (thoi gian chay / chu ky)
    print(f"  CPU load do duoc = {busy}/{len(chart)} = {100 * busy // len(chart)} %,"
          f" tinh tay = {round(100 * u)} %")
    return os_, chart


def scenario2(use_ceiling):
    """L giu resource, H can resource, M khong dung resource: priority inversion."""
    tasks = [
        Task("H", 3, [("get", "RES_CAN"), ("run", 1), ("rel", "RES_CAN"), ("end",)]),
        Task("M", 2, [("run", 6), ("end",)]),
        Task("L", 1, [("get", "RES_CAN"), ("run", 4), ("rel", "RES_CAN"), ("run", 1), ("end",)], autostart=True),
    ]
    res = [Resource("RES_CAN", ceiling=2)]          # ceiling = uu tien cao nhat dung no (H)
    alarms = [Alarm("kich_H", "H", 1, 100), Alarm("kich_M", "M", 2, 100)]
    os_ = Os(tasks, res, alarms, use_ceiling=use_ceiling)
    chart = os_.run(16)
    title = ("Kich ban 2b: CO priority ceiling (cach OSEK lam)" if use_ceiling
             else "Kich ban 2a: KHONG co ceiling (mutex thuong) -> priority inversion")
    show(title, os_, chart)
    return os_, chart


def scenario3():
    """Basic task bi kich hoat khi lan truoc chua xong: E_OS_LIMIT."""
    tasks = [Task("S", 2, [("run", 7), ("end",)], max_act=1)]
    os_ = Os(tasks, alarms=[Alarm("Alarm_5ms", "S", 0, 5)])
    chart = os_.run(15)
    show("Kich ban 3: task chay 7 ms nhung alarm kich moi 5 ms, max_activations = 1", os_, chart)
    return os_, chart


def scenario4():
    """Extended task cho event, ISR loai 2 (gia lap bang task R) SetEvent."""
    tasks = [
        Task("R", 4, [("run", 1), ("set", "E", 0x1), ("end",)]),   # dong vai ISR cat 2 nhan CAN
        Task("E", 2, [("wait", 0x1), ("run", 2), ("loop", 0)], extended=True, autostart=True),
        Task("B", 1, [("run", 20), ("end",)], autostart=True),
    ]
    os_ = Os(tasks, alarms=[Alarm("can_rx", "R", 3, 8)])
    chart = os_.run(20)
    show("Kich ban 4: extended task E WaitEvent, 'ISR' R SetEvent moi 8 ms, B chay nen", os_, chart)
    return os_, chart


if __name__ == "__main__":
    which = sys.argv[1] if len(sys.argv) > 1 else "all"
    if which in ("1", "all"):
        scenario1()
    if which in ("2", "all"):
        scenario2(False)
        scenario2(True)
    if which in ("3", "all"):
        scenario3()
    if which in ("4", "all"):
        scenario4()
