# Port FTLC giúp gì cho Rux và S

Ghi ngày 31/12/2026. Chỉ ghi việc đã xảy ra trong đợt port; chỗ nào chưa đo thì nói rõ.

## Cho Rux (trình biên dịch và ngôn ngữ)

- **Biên dịch nhanh hơn nhiều.** Cách làm của FTLC gợi ý đợt tối ưu `ruxc`. Đo trên cùng mã nguồn, không dùng cache
  chứng minh: `rux/rux.rux` từ 31,3 s còn 2,33 s; `x64.rux` 1,78 s còn 0,47 s (rul-lang `doc/design/compile-speed.md`).
- **Giới hạn được nâng.** Module lớn của bản port làm cạn vùng nhớ của phần chứng minh; các sức chứa đã tăng 4 lần
  (rul-lang `6940564f`), giới hạn số arena cũng được nâng. Không nới lỏng kiểm tra nào.
- **Phép thử cỡ lớn.** Một trình biên dịch C/C++ là chương trình khó cho Rux hơn mọi ví dụ trước đó, nên lộ ra
  những chỗ gò bó: tối đa 4 tham số không phải vùng nhớ, mọi chỉ số phải chứng minh, arena cỡ cố định,
  `forall` trong `ensures` chưa nằm trong phần chứng minh được. Những chỗ này **chưa được sửa**.
- **Gọi C.** `extern "libc.so.6"` đã thử chạy được với `strlen`.

## Cho S

- Viết thử vài hàm thật của FTLC bằng spec (các bước tối ưu) cho thấy S cần gì, và **spec chưa đủ để sinh mã
  đúng**: phần lớn lần thử không khớp kết quả của FTLC. Có một lần thêm một dòng `keeps` làm một bước tối ưu từ
  0/54 lên 49/54 tệp đúng.
- Test do AI tự viết không bắt được lỗi; cần công cụ so với bản gốc.
- Phép thử A/B (port có spec S và không có) **chưa cho kết luận** S tiết kiệm token.

## Chung

- Quy trình nhiều agent: `rux/REWRITE-PLAYBOOK.md`.

## Chưa giúp được

- Bản port **chưa thay được** FTLC: chưa đủ tính năng, và mã sinh ra còn chậm hơn.
- Phần lớn mã port có chỉ số được chứng minh nằm trong mảng, nhưng **chưa có chứng minh về đúng đắn** (rằng mã
  sinh ra khớp nghĩa của chương trình); điều đó chỉ được kiểm bằng so sánh với FTLC.
