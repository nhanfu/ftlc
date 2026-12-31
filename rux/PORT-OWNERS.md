# Ai đang port phần nào (cập nhật 2026-12-31)

Nhóm agent trên máy cục bộ ghi ở đây. Agent cloud: **không sửa** các phần trong bảng "Đang giữ", đẩy code lên
nhánh `claude/ftlc-port-cloud-*`, tách từ `rux-port`. Các nhánh `oc/*` chỉ nằm trên máy cục bộ; khi qua cổng
kiểm tra chúng được gộp vào `rux-port` và push lên.

## Đang giữ (agent cục bộ)

| Phần | Việc | Nhánh |
|---|---|---|
| `rux/pp`, `rux/ccast`, `rux/ccsema` | link và chạy thật zlib, Lua 5.4 | `oc/w-run` |
| `rux/ccemit`, `rux/ccdriver`, `rux/ccasm`, `rux/ccelf`, `rux/cctests` | sửa lỗi sinh mã, so kết quả với FTLC | `oc/w-emit` |
| `rux/ccwasm` | WebAssembly đợt 4 (đang chờ chạy) | `oc/w-wasm4` |
| `rux/irlib`, `rux/ccir-ref` | bổ sung thư viện IR và công cụ tham chiếu | `oc/sn-irlib` |
| `rux/ccfn-` mới cho `prefetch_tree_descents`, `prefetch_search_probes`, `infer_noreturn`, `thread_decided_branches_copy_joins` | port bước tối ưu | `oc/cw-9` |

## Đã xong, không làm lại

Mọi thư mục `rux/ccfn-*` và `rux/ccir-*` đã có trên `rux-port`. Trước khi port một bước, tìm tên hàm C++ của nó
trong `rux/` vì có bước đã port dưới tên khác (ví dụ `extend.cpp` nằm trong `rux/ccir-extend`).

## Còn trống cho agent cloud

- Các thư mục `rux/` không có trong bảng "Đang giữ", ví dụ `ccdiag`, `ccdiagopt`, `ccfixit`, `ccformat`, `cchash`,
  `ccsemver`, `cclisting`, `ccmkimage`, `ccvscode`.
- Các bước tối ưu chưa port: `unroll*`, `unswitch`, `unroll_jam`, `exception_flag`, `vector_buffers`,
  `register_args`, `return_in_registers`, `inline_calls`, `local_value_numbering`, họ `ifconvert`, các bước bộ nhớ,
  `vectorize*`, `slp*`, `sroa*`, `bitloop`, `coroutines`, các bước bảng hằng. Phần lớn đang bị chặn vì `irlib`
  còn thiếu thông tin. Nên chờ `oc/sn-irlib` được gộp, và không tự sửa `irlib`.

Nhóm cục bộ sẽ xem các nhánh `claude/ftlc-port-cloud-*` trước khi giao việc mới, để không làm trùng.
