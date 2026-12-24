/* Phiên bản MACRO của các hàm thao tác bit (bản hàm: bits_operations_funcs.c).
 * Biên dịch: gcc -std=c99 -Wall -Wextra -Wconversion -o t test_bits.c bits_operations_marco.c && ./t
 *
 * Lưu ý chung: n, pos phải < 32. Dịch một số 32 bit đi >= 32 bit là UB (hành vi không xác định).
 *
 * 3 quy tắc khi viết macro:
 * 1. Bọc MỖI tham số trong ngoặc: (x), (n). Vì macro chỉ thay chữ, không tính trước.
 *    Ví dụ #define BAD_CLEAR(x, n) (x & ~(1U << n)) rồi gọi BAD_CLEAR(a | b, 3):
 *    thành (a | b & ~(1U << 3)). '&' ưu tiên hơn '|' nên = a | (b & ~mask) -> bit 3
 *    của a không bị xóa. Có ngoặc (x) thì thành ((a | b) & ~mask) -> đúng.
 * 2. Bọc CẢ biểu thức trong ngoặc, để dùng trong biểu thức lớn hơn vẫn đúng: !BIT_READ(x, n).
 * 3. Macro không phải hàm: tham số xuất hiện bao nhiêu lần thì được tính bấy nhiêu lần.
 *    IS_POWER_OF_TWO(i++) sẽ tăng i 3 lần -> đừng truyền biểu thức có tác dụng phụ (++, gọi hàm).
 *    Macro cũng không kiểm tra kiểu: hãy truyền số unsigned (uint32_t, 0x..U).
 *
 * Thường macro được đặt trong file .h để file khác #include rồi dùng. Ở đây để chung
 * trong .c, kèm hàm bọc bên dưới mỗi macro, để test_bits.c vẫn link và kiểm thử được.
 */
#include <stdint.h>
#include <stdbool.h>

/* BIT_SET: bật bit n lên 1, các bit khác giữ nguyên.
 * - 1U << n tạo "mặt nạ" chỉ có bit n bằng 1.
 * - OR với 1 luôn ra 1, OR với 0 giữ nguyên -> chỉ bit n bị bật.
 *   Ví dụ x = 0b0000, n = 3:  0b0000 | 0b1000 = 0b1000
 * Macro trả về giá trị mới, không sửa x. Muốn sửa trực tiếp: x = BIT_SET(x, n);
 */
#define BIT_SET(x, n)       ((x) | (1U << (n)))

uint32_t bit_set(uint32_t x, unsigned n) { return BIT_SET(x, n); }

/* BIT_CLEAR: xóa bit n về 0, các bit khác giữ nguyên.
 * - ~(1U << n) đảo mặt nạ: mọi bit bằng 1, riêng bit n bằng 0.
 * - AND với 0 luôn ra 0, AND với 1 giữ nguyên -> chỉ bit n bị xóa.
 *   Ví dụ x = 0xFF, n = 0:  0b11111111 & 0b11111110 = 0b11111110 (0xFE)
 */
#define BIT_CLEAR(x, n)     ((x) & ~(1U << (n)))

uint32_t bit_clear(uint32_t x, unsigned n) { return BIT_CLEAR(x, n); }

/* BIT_TOGGLE: đảo bit n (0 -> 1, 1 -> 0), các bit khác giữ nguyên.
 * - XOR với 1 đảo bit, XOR với 0 giữ nguyên.
 *   Ví dụ x = 0x0F, n = 4:  0b00001111 ^ 0b00010000 = 0b00011111 (0x1F)
 */
#define BIT_TOGGLE(x, n)    ((x) ^ (1U << (n)))

uint32_t bit_toggle(uint32_t x, unsigned n) { return BIT_TOGGLE(x, n); }

/* BIT_READ: đọc bit n, ra 1 nếu bit đó bằng 1, ra 0 nếu bằng 0.
 * - x >> n kéo bit n về vị trí bit 0.
 * - & 1U bỏ hết các bit khác, chỉ còn 0 hoặc 1.
 *   Ví dụ x = 0x2000 (chỉ bit 13 bằng 1), n = 13: (x >> 13) = 1, & 1U = 1 -> 1
 */
#define BIT_READ(x, n)      ((((x) >> (n)) & 1U) != 0U)

bool bit_read(uint32_t x, unsigned n) { return BIT_READ(x, n); }

/* COUNT_ONES: đếm số bit 1 trong x, ghi kết quả vào out.
 * - Thuật toán cách 2: x & (x - 1) xóa đúng bit 1 thấp nhất của x.
 *   Mỗi vòng xóa một bit 1 -> số vòng lặp = số bit 1.
 *   Ví dụ x = 0b1100: 0b1100 & 0b1011 = 0b1000; 0b1000 & 0b0111 = 0 -> out = 2
 * - Cần vòng lặp nên không viết thành một biểu thức được. Dùng macro dạng câu lệnh
 *   do { ... } while (0): cả khối thành MỘT câu lệnh, dùng an toàn sau if không có { }.
 *   Vì là câu lệnh nên không "trả về" được, phải ghi kết quả vào biến out.
 * - v_ là bản sao của x: x chỉ được tính một lần, và biến gốc không bị sửa.
 *   Tên có '_' ở cuối để không trùng tên biến của người gọi.
 */
#define COUNT_ONES(x, out)              \
    do {                                \
        uint32_t v_ = (x);              \
        (out) = 0U;                     \
        while (v_ != 0U) {              \
            v_ &= (v_ - 1U);            \
            (out)++;                    \
        }                               \
    } while (0)

unsigned count_ones(uint32_t x) { unsigned c; COUNT_ONES(x, c); return c; }

/* IS_POWER_OF_TWO: x có phải lũy thừa của 2 không (1, 2, 4, 8, ...).
 * - Lũy thừa của 2 có đúng một bit 1. x & (x - 1) xóa bit 1 thấp nhất;
 *   nếu kết quả bằng 0 thì x chỉ có một bit 1.
 *   Ví dụ x = 64 = 0b01000000: 0b01000000 & 0b00111111 = 0 -> 1
 *         x = 96 = 0b01100000: 0b01100000 & 0b01011111 = 0b01000000 -> 0
 * - Phải loại x = 0 riêng: 0 & (0 - 1) cũng bằng 0, nhưng 0 không phải lũy thừa của 2.
 * - x xuất hiện 3 lần -> được tính 3 lần (quy tắc 3 ở đầu file).
 */
#define IS_POWER_OF_TWO(x)  (((x) != 0U) && (((x) & ((x) - 1U)) == 0U))

bool is_power_of_two(uint32_t x) { return IS_POWER_OF_TWO(x); }

/* REVERSE_BITS: đảo thứ tự 8 bit của b (bit 0 <-> bit 7, ...), ghi kết quả vào out.
 * - Mỗi vòng: r_ dịch trái 1 để chừa chỗ, lấy bit thấp nhất của b_ đặt vào bit 0
 *   của r_, rồi b_ dịch phải 1 để đưa bit kế tiếp xuống.
 * - Bit nào lấy ra trước sẽ bị đẩy đi xa nhất, nên bit 0 của b thành bit 7 của r_.
 *   Ví dụ b = 0xB4 = 0b10110100 -> out = 0b00101101 (0x2D)
 * - Có vòng lặp nên cũng dùng do { ... } while (0) như COUNT_ONES.
 * - Ép kiểu (uint8_t) vì phép dịch tự nâng lên int; -Wconversion sẽ cảnh báo nếu thiếu.
 */
#define REVERSE_BITS(b, out)                                \
    do {                                                    \
        uint8_t b_ = (b);                                   \
        uint8_t r_ = 0U;                                    \
        for (unsigned i_ = 0U; i_ < 8U; i_++) {             \
            r_ = (uint8_t)((r_ << 1) | (b_ & 1U));          \
            b_ = (uint8_t)(b_ >> 1);                        \
        }                                                   \
        (out) = r_;                                         \
    } while (0)

uint8_t reverse_bits(uint8_t b) { uint8_t r; REVERSE_BITS(b, r); return r; }

/* FIELD_WRITE: ghi val vào trường rộng len bit bắt đầu từ bit pos của reg,
 * các bit ngoài trường giữ nguyên. Đây là cách cấu hình thanh ghi ngoại vi.
 * - FIELD_MASK(len) tạo len bit 1 ở thấp nhất: (1U << len) - 1U. Ví dụ len = 4 -> 0b1111.
 *   Riêng len = 32 thì dùng thẳng 0xFFFFFFFF, vì 1U << 32 là UB.
 * - << pos đưa mặt nạ lên đúng vị trí trường.
 * - reg & ~mask xóa trường cũ về 0; (val << pos) & mask đưa val vào vị trí và cắt
 *   phần val quá rộng; OR hai phần lại.
 *   Ví dụ reg = 0x44444444, pos = 20, len = 4, val = 0x2:
 *     mask = 0x00F00000, reg & ~mask = 0x44044444, val << 20 = 0x00200000
 *     kết quả = 0x44244444
 * - Tách FIELD_MASK thành macro riêng cho dễ đọc; macro được phép gọi macro khác.
 * - (uint32_t)(val): ép về unsigned 32 bit trước khi dịch, vì macro không tự đổi kiểu.
 */
#define FIELD_MASK(len)     (((len) >= 32U) ? 0xFFFFFFFFU : ((1U << (len)) - 1U))
#define FIELD_WRITE(reg, pos, len, val)                     \
    (((reg) & ~(FIELD_MASK(len) << (pos))) |                \
     (((uint32_t)(val) << (pos)) & (FIELD_MASK(len) << (pos))))

uint32_t field_write(uint32_t reg, unsigned pos, unsigned len, uint32_t val)
{
    return FIELD_WRITE(reg, pos, len, val);
}

/* SWAP_BYTES: đảo thứ tự 4 byte (đổi endian: little <-> big). 0x11223344 -> 0x44332211.
 * Đưa từng byte tới vị trí mới rồi OR lại:
 *   x >> 24                 : byte 3 (0x11) về byte 0 -> 0x00000011
 *   (x >> 8)  & 0x0000FF00  : byte 2 (0x22) về byte 1 -> 0x00002200
 *   (x << 8)  & 0x00FF0000  : byte 1 (0x33) lên byte 2 -> 0x00330000
 *   x << 24                 : byte 0 (0x44) lên byte 3 -> 0x44000000
 * Hai phần giữa cần mask vì phép dịch kéo theo cả các byte khác.
 * Hai phần ngoài không cần: các bit bị đẩy ra ngoài 32 bit sẽ mất, chỗ trống được điền 0.
 * x phải là uint32_t: với số có dấu, x >> 24 có thể điền bit 1 vào bên trái.
 */
#define SWAP_BYTES(x)                                       \
    (((x) >> 24) | (((x) >> 8) & 0x0000FF00U) |             \
     (((x) << 8) & 0x00FF0000U) | ((x) << 24))

uint32_t swap_bytes(uint32_t x) { return SWAP_BYTES(x); }
