w05_osek: Automotive W05, Phan 11 (mo phong bo lap lich OSEK/AUTOSAR OS)

Can Python 3.8 tro len, khong can cai them thu vien.

  python osek_sim.py        chay ca 4 kich ban, in bieu do theo tung ms
  python osek_sim.py 2      chi kich ban 2 (priority inversion va priority ceiling)
  python test_osek.py       bai tu kiem tra: phai ra "10 dung, 0 sai"

Kich ban 1: 3 task chu ky bang alarm (5, 10, 20 ms), CPU load 80 %
Kich ban 2: resource RES_CAN, khong co va co priority ceiling
Kich ban 3: basic task bi kich hoat lai khi chua xong -> E_OS_LIMIT
Kich ban 4: extended task cho event, "ISR" dat event

Day la mo hinh de hoc, khong phai OS that: moi lenh "run" ton dung 1 tick (1 ms).
