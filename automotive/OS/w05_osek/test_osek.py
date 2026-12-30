"""Bai thu tu kiem tra cho osek_sim.py. Chay: python test_osek.py"""
import io, contextlib
import osek_sim as o

ok = 0
fail = 0
def check(cond, msg):
    global ok, fail
    if cond:
        ok += 1
    else:
        fail += 1
        print("SAI:", msg)

with contextlib.redirect_stdout(io.StringIO()):
    s1, c1 = o.scenario1()
    s2a, c2a = o.scenario2(False)
    s2b, c2b = o.scenario2(True)
    s3, c3 = o.scenario3()
    s4, c4 = o.scenario4()

check(c1[:16] == "ABBBCACCCCABBBCA", "kich ban 1: thu tu chay 16 ms dau")
check(c1.count(".") == 8, "kich ban 1: CPU load 80 %")
check(max(s1.tasks["C"].resp) == 15, "kich ban 1: response time C = 15 ms")
check(c2a[:12] == "LLMMMMMMLLHL", "kich ban 2a: M chen vao giua, H phai doi")
check(s2a.tasks["H"].resp == [10], "kich ban 2a: H mat 10 ms")
check(c2b[:12] == "LLLLHMMMMMML", "kich ban 2b: L chay het doan gang roi H chay ngay")
check(s2b.tasks["H"].resp == [4], "kich ban 2b: H chi mat 4 ms")
check(("E_OS_LIMIT" in [e[2] for e in s3.errors]), "kich ban 3: lan kich hoat thu 2 bi tu choi")
check(c4[3:6] == "REE", "kich ban 4: E chay ngay sau 'ISR' R")
check(s4.tasks["R"].resp == [1, 1, 1], "kich ban 4: R chay 3 lan")

print(f"{ok} dung, {fail} sai")
