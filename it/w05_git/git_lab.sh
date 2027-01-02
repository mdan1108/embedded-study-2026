#!/usr/bin/env bash
# IT W05: tao mot repo tap de luyen conflict va cherry-pick.
# Chay trong Git Bash (Windows) hoac terminal Linux/macOS:  bash git_lab.sh
set -e
rm -rf lab && mkdir lab && cd lab
git init -q -b main
git config user.name  "Hoc Vien"
git config user.email "hocvien@example.com"

cat > Can_Cfg.h <<'H'
#define CAN_BAUDRATE   500000U
#define CAN_TX_TIMEOUT 10U
H
git add Can_Cfg.h && git commit -q -m "Them cau hinh CAN"

# Nhanh feature: doi baudrate va sua mot loi o file khac
git switch -q -c feature/can-250k
sed -i 's/500000U/250000U/' Can_Cfg.h
git commit -q -am "Doi baudrate CAN sang 250 kbit/s"
echo "/* sua loi: timeout tinh bang ms */" > Fix.txt
git add Fix.txt && git commit -q -m "Sua loi don vi timeout"

# Trong luc do, main cung doi dung dong baudrate
git switch -q main
sed -i 's/500000U/1000000U/' Can_Cfg.h
git commit -q -am "Doi baudrate CAN sang 1 Mbit/s"

echo "Repo tap da san sang trong thu muc lab/. Lich su:"
git log --oneline --graph --all
