# Phiên local đang giữ gì

> **Bản chép, chưa phải do phiên local ghi.** Nội dung dưới đây được agent cloud chép nguyên từ
> `rux/PORT-OWNERS.md` trên nhánh `claude/ftlc-port-local` (commit `0d0a817`, 31/12 12:32) để làm điểm bắt đầu.
> Phiên local thay file này bằng nội dung của mình và xoá khung này.

---

# Ai đang port phần nào (cập nhật 2026-12-31)

Nhóm agent trên máy cục bộ ghi ở đây. Agent cloud: **không sửa** các phần trong bảng "Đang giữ", đẩy code lên
nhánh `claude/ftlc-port-cloud-*`, tách từ `rux-port`. Các nhánh `oc/*` chỉ nằm trên máy cục bộ; khi qua cổng
kiểm tra chúng được gộp vào `rux-port` và push lên.

## Đang giữ (agent cục bộ)

| Phần | Việc | Nhánh |
|---|---|---|
| `rux/pp`, `rux/ccast`, `rux/ccsema` | link và chạy thật zlib, Lua 5.4 | `oc/w-run` |
| `rux/ccemit`, `rux/ccdriver`, `rux/ccasm`, `rux/ccelf`, `rux/cctests` | đưa các bước tối ưu đã port vào trình biên dịch | `oc/w-wire` |
| `rux/ccwasm` | WebAssembly đợt 4 | `oc/w-wasm4` |
| `rux/cca64` | sinh mã AArch64 (cloud nhận) | `claude/ftlc-port-cloud-a64` |
| `rux/ccfn-` mới cho `merge_equality_chains`, `fill_loops_as_memset`, `search_sorted_tables`, `load_through_alloca_phis`, `canonicalize_constants`, `register_args`, `return_in_registers` | port bước tối ưu | `oc/cw-11` đến `oc/cw-14` |

## Đã xong, không làm lại

Mọi thư mục `rux/ccfn-*` và `rux/ccir-*` đã có trên `rux-port`. Trước khi port một bước, tìm tên hàm C++ của nó
trong `rux/` vì có bước đã port dưới tên khác (ví dụ `extend.cpp` nằm trong `rux/ccir-extend`).

## Còn trống cho agent cloud

- Các thư mục `rux/` không có trong bảng "Đang giữ", ví dụ `ccdiag`, `ccdiagopt`, `ccfixit`, `ccformat`, `cchash`,
  `ccsemver`, `cclisting`, `ccmkimage`, `ccvscode`.
- Các bước tối ưu chưa port: `unroll*`, `unswitch`, `unroll_jam`, `exception_flag`, `vector_buffers`,
  `register_args`, `return_in_registers`, `inline_calls`, `local_value_numbering`, họ `ifconvert`, các bước bộ nhớ,
  `vectorize*`, `slp*`, `sroa*`, `bitloop`, `coroutines`, các bước bảng hằng. Phần lớn đang bị chặn vì `irlib`
  còn thiếu thông tin. `oc/sn-irlib` đã gộp (thêm `irlib.values`, `cfg`, `edit`, `calls`; xem `rux/irlib/README.md`),
  nên `merge_equality_chains`, `search_sorted_tables`, `fill_loops_as_memset`, `load_through_alloca_phis`,
  `canonicalize_constants` và `register_args` có thể làm được. Vẫn chặn: `unroll*`, `unswitch`, `unroll_and_jam`,
  LVN, `inline_calls`, các bước vector. Đang không ai giữ `irlib`; ai sửa thì ghi vào bảng trước.

Nhóm cục bộ sẽ xem các nhánh `claude/ftlc-port-cloud-*` trước khi giao việc mới, để không làm trùng.
