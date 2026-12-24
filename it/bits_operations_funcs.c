/* Code C tay 1: tự viết các hàm dưới đây, không gợi ý, có bấm giờ.
 * Biên dịch: gcc -std=c99 -Wall -Wextra -Wconversion -o t test_bits.c bits.c && ./t
 *
 * Lưu ý chung: n, pos phải < 32. Dịch một số 32 bit đi >= 32 bit là UB (hành vi không xác định).
 */
#include <stdint.h>
#include <stdbool.h>

/* bit_set: bật bit n lên 1, các bit khác giữ nguyên.
 * - 1U << n tạo "mặt nạ" chỉ có bit n bằng 1.
 * - OR với 1 luôn ra 1, OR với 0 giữ nguyên -> chỉ bit n bị bật.
 *   Ví dụ x = 0b0000, n = 3:  0b0000 | 0b1000 = 0b1000
 */
uint32_t bit_set(uint32_t x, unsigned n)
{
    x |= (1U << n);
    return x;
}

/* bit_clear: xóa bit n về 0, các bit khác giữ nguyên.
 * - ~(1U << n) đảo mặt nạ: mọi bit bằng 1, riêng bit n bằng 0.
 * - AND với 0 luôn ra 0, AND với 1 giữ nguyên -> chỉ bit n bị xóa.
 *   Ví dụ x = 0xFF, n = 0:  0b11111111 & 0b11111110 = 0b11111110 (0xFE)
 */
uint32_t bit_clear(uint32_t x, unsigned n)
{
    x &= ~(1U << n);
    return x;
}

/* bit_toggle: đảo bit n (0 -> 1, 1 -> 0), các bit khác giữ nguyên.
 * - XOR với 1 đảo bit, XOR với 0 giữ nguyên.
 *   Ví dụ x = 0x0F, n = 4:  0b00001111 ^ 0b00010000 = 0b00011111 (0x1F)
 *   Gọi lần nữa sẽ ra lại 0x0F.
 */
uint32_t bit_toggle(uint32_t x, unsigned n)
{
    x ^= (1U << n);
    return x;
}

/* bit_read: đọc bit n, trả về true nếu bit đó bằng 1.
 * - x >> n kéo bit n về vị trí bit 0.
 * - & 1U bỏ hết các bit khác, chỉ còn 0 hoặc 1.
 *   Ví dụ x = 0x2000 (chỉ bit 13 bằng 1), n = 13: (x >> 13) = 1, & 1U = 1 -> true
 * Lỗi cũ: '==' được tính trước '&', nên phải có ngoặc; và 'else;' thừa dấu ';'.
 */
bool     bit_read(uint32_t x, unsigned n)
{
    return ((x >> n) & 1U) != 0U;
}

/* count_ones (cách 1): đếm số bit 1 trong x.
 * - Lần lượt kéo từng bit i (0..31) về vị trí 0 bằng x >> i, & 1U để đọc nó.
 * - Bit nào bằng 1 thì tăng count. Luôn lặp đủ 32 lần.
 *   Ví dụ x = 0xF0 = 0b11110000: bit 4..7 bằng 1 -> count = 4
 */
unsigned count_ones(uint32_t x)
{
    unsigned count = 0;
    for (uint32_t i = 0; i <= 31; i++)
    {
        if (((x >> i) & 1U) == 1U)
        count ++;
    }
    return count;
}

/* count_ones (cách 2): x & (x - 1) xóa đúng bit 1 thấp nhất của x.
 * - Trừ 1 làm bit 1 thấp nhất thành 0 và các bit 0 phía dưới nó thành 1;
 *   AND lại với x thì phần đó về 0 hết.
 * - Mỗi vòng xóa một bit 1 -> số vòng lặp = số bit 1. Nhanh hơn cách 1 khi x ít bit 1.
 *   Ví dụ x = 0b1100: 0b1100 & 0b1011 = 0b1000; 0b1000 & 0b0111 = 0 -> count = 2
 */
// unsigned count_ones(uint32_t x)
// {
//     unsigned count = 0;          /* lỗi cũ: chưa khởi tạo */
//     while (x != 0U)
//     {
//         x &= (x - 1U);           /* lỗi cũ: thiếu '=' nên x không đổi -> lặp vô hạn */
//         count ++;
//     }
//     return count;
// }

/* is_power_of_two: x có phải lũy thừa của 2 không (1, 2, 4, 8, ...).
 * - Lũy thừa của 2 có đúng một bit 1. Dùng mẹo của cách 2: x & (x - 1) xóa bit 1
 *   thấp nhất; nếu kết quả bằng 0 thì x chỉ có một bit 1.
 *   Ví dụ x = 64 = 0b01000000: 0b01000000 & 0b00111111 = 0 -> true
 *         x = 96 = 0b01100000: 0b01100000 & 0b01011111 = 0b01000000 -> false
 * - Phải loại x = 0 riêng: 0 & (0 - 1) cũng bằng 0, nhưng 0 không phải lũy thừa của 2.
 */
bool     is_power_of_two(uint32_t x)
{
    return (x != 0U) && ((x & (x - 1U)) == 0U);
}

/* reverse_bits: đảo thứ tự 8 bit (bit 0 <-> bit 7, bit 1 <-> bit 6, ...).
 * - Mỗi vòng: r dịch trái 1 để chừa chỗ, lấy bit thấp nhất của b (b & 1U) đặt vào
 *   bit 0 của r, rồi b dịch phải 1 để đưa bit kế tiếp xuống.
 * - Bit nào lấy ra trước sẽ bị đẩy đi xa nhất, nên bit 0 của b thành bit 7 của r.
 *   Ví dụ b = 0xB4 = 0b10110100 -> r = 0b00101101 (0x2D)
 * - Ép kiểu (uint8_t) vì phép dịch tự nâng lên int; -Wconversion sẽ cảnh báo nếu thiếu.
 */
uint8_t  reverse_bits(uint8_t b)
{
    uint8_t r = 0;
    for (unsigned i = 0; i < 8U; i++)
    {
        r = (uint8_t)((r << 1) | (b & 1U));
        b = (uint8_t)(b >> 1);
    }
    return r;
}

/* field_write: ghi val vào trường rộng len bit bắt đầu từ bit pos của reg,
 * các bit ngoài trường giữ nguyên. Đây là cách cấu hình thanh ghi ngoại vi.
 * - (1U << len) - 1U tạo len bit 1 ở thấp nhất. Ví dụ len = 4 -> 0b1111.
 *   Riêng len = 32 thì dùng thẳng 0xFFFFFFFF, vì 1U << 32 là UB.
 * - mask <<= pos đưa mặt nạ lên đúng vị trí trường.
 * - reg & ~mask xóa trường cũ về 0; (val << pos) & mask đưa val vào vị trí và cắt
 *   phần val quá rộng; OR hai phần lại.
 *   Ví dụ reg = 0x44444444, pos = 20, len = 4, val = 0x2:
 *     mask = 0x00F00000, reg & ~mask = 0x44044444, val << 20 = 0x00200000
 *     kết quả = 0x44244444
 */
uint32_t field_write(uint32_t reg, unsigned pos, unsigned len, uint32_t val)
{
    uint32_t mask = (len >= 32U) ? 0xFFFFFFFFU : ((1U << len) - 1U);
    mask <<= pos;
    return (reg & ~mask) | ((val << pos) & mask);
}

/* swap_bytes: đảo thứ tự 4 byte (đổi endian: little <-> big). 0x11223344 -> 0x44332211.
 * Đưa từng byte tới vị trí mới rồi OR lại:
 *   x >> 24                 : byte 3 (0x11) về byte 0 -> 0x00000011
 *   (x >> 8)  & 0x0000FF00  : byte 2 (0x22) về byte 1 -> 0x00002200
 *   (x << 8)  & 0x00FF0000  : byte 1 (0x33) lên byte 2 -> 0x00330000
 *   x << 24                 : byte 0 (0x44) lên byte 3 -> 0x44000000
 * Hai dòng giữa cần mask vì phép dịch kéo theo cả các byte khác.
 * Hai dòng ngoài không cần: các bit bị đẩy ra ngoài 32 bit sẽ mất, chỗ trống được điền 0.
 */
uint32_t swap_bytes(uint32_t x)
{
    return (x >> 24) | ((x >> 8) & 0x0000FF00U) | ((x << 8) & 0x00FF0000U) | (x << 24);
}
