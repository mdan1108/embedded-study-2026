# Bài tập 2: tạo HardFault số 1 rồi đọc lý do
# Đổi số 1 thành 2, 3, 4 để thử các lỗi khác
target remote :3333
break main
continue
set var g_test = 1
break HardFault_Handler
continue
bt
info registers pc lr sp xpsr
x/8wx $sp
break fault.c:34
continue
print/x g_fault
list *g_fault.pc
