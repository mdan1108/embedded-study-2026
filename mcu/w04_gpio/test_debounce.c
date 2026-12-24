#include <stdio.h>
#include "debounce.h"
/* Mo phong nut nay 5 ms (0 1 0 1 1 0 1 ...) roi giu nhan 40 ms, nay khi nha, giu nha */
int main(void){
  const char *seq =
    "0000010110100111111111111111111111111111111111111111" /* nhan co doi */
    "1110100000000000000000000000000000";                  /* nha co doi */
  debounce_t d; debounce_init(&d,0); int ev=0;
  for (int ms=0; seq[ms]; ms++){
    uint8_t raw = (uint8_t)(seq[ms]-'0');
    if (debounce_update(&d, raw)) { ev++; printf("su kien NHAN o ms %d\n", ms); }
  }
  printf("so lan nhan dem duoc: %d (dung la 1)\n", ev);
  /* khong chong doi: dem canh len */
  int naive=0; char prev='0'; for (int ms=0; seq[ms]; ms++){ if(seq[ms]=='1'&&prev=='0') naive++; prev=seq[ms]; }
  printf("neu chi dem canh len, khong chong doi: %d lan\n", naive);
  return 0;
}
