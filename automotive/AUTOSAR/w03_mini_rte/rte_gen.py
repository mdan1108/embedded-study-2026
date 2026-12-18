"""RTE generator mini: doc swc.json, sinh Rte.h va Rte.c (giong DaVinci/ISOLAR o muc do rat nho)."""
import json
import sys

cfg = json.load(open(sys.argv[1] if len(sys.argv) > 1 else "swc.json"))
de = cfg["data_elements"]

def runnable_info(name):
    for swc, s in cfg["swcs"].items():
        for r in s["runnables"]:
            if r["name"] == name:
                return swc, s, r
    raise SystemExit(f"Loi: runnable {name} khong co trong swcs")

h = ["/* Rte.h: FILE SINH TU DONG boi rte_gen.py, khong sua tay */",
     "#ifndef RTE_H", "#define RTE_H", '#include "Std_Types.h"', ""]
c = ["/* Rte.c: FILE SINH TU DONG boi rte_gen.py, khong sua tay */",
     '#include "Rte.h"', ""]

# 1. Bo dem du lieu cho moi data element (Sender-Receiver, last-is-best)
for name, typ in de.items():
    c.append(f"static {typ} Rte_Buf_{name};")
c.append("")

# 2. API cho tung SWC
for swc, s in cfg["swcs"].items():
    h.append(f"/* ---- SWC {swc} ---- */")
    for elem in s["provides"]:
        typ = de[elem]
        h.append(f"Std_ReturnType Rte_Write_{swc}_{elem}({typ} value);")
        c += [f"Std_ReturnType Rte_Write_{swc}_{elem}({typ} value)",
              "{", f"    Rte_Buf_{elem} = value;", "    return RTE_E_OK;", "}", ""]
    for elem in s["requires"]:
        typ = de[elem]
        implicit = any(r["access"] == "implicit" for r in s["runnables"])
        if implicit:
            h.append(f"#define RTE_IMPLICIT_{swc}")
            h.append(f"{typ} Rte_IRead_{swc}_{elem}(void);")
            c += [f"static {typ} Rte_Copy_{swc}_{elem};",
                  f"{typ} Rte_IRead_{swc}_{elem}(void)",
                  "{", f"    return Rte_Copy_{swc}_{elem};   /* ban sao chup luc runnable bat dau */", "}", ""]
        else:
            h.append(f"Std_ReturnType Rte_Read_{swc}_{elem}({typ} *value);")
            c += [f"Std_ReturnType Rte_Read_{swc}_{elem}({typ} *value)",
                  "{", f"    *value = Rte_Buf_{elem};          /* doc ngay luc goi */", "    return RTE_E_OK;", "}", ""]
    for r in s["runnables"]:
        h.append(f"void {r['name']}(void);")
    h.append("")

# 3. Than task: goi runnable theo dung thu tu trong cau hinh
for t in sorted(cfg["tasks"], key=lambda t: -t["priority"]):
    h.append(f"void {t['name']}(void);   /* chu ky {t['period_ms']} ms, uu tien {t['priority']} */")
    c += [f"void {t['name']}(void)", "{"]
    for rn in t["runnables"]:
        swc, s, r = runnable_info(rn)
        if r["access"] == "implicit":
            for elem in s["requires"]:
                c.append(f"    Rte_Copy_{swc}_{elem} = Rte_Buf_{elem};   /* implicit: chup truoc */")
        c.append(f"    {rn}();")
    c += ["}", ""]
h += ["", "#endif"]

open("Rte.h", "w").write("\n".join(h) + "\n")
open("Rte.c", "w").write("\n".join(c))
print("Da sinh Rte.h va Rte.c:", ", ".join(t["name"] for t in cfg["tasks"]))
