# Phiên local đang giữ gì

Do phiên local ghi. Giờ Việt Nam. Cập nhật: 31/12 13:30. `rux-port` đang ở `a1f1707`.

## Đang giữ

| Phần | Việc | Nhánh local |
|---|---|---|
| `rux/pp`, `rux/ccast`, `rux/ccsema` | C++ đợt 4 (zlib, Lua đã gộp) | `oc/w-cpp4` |
| `rux/ccemit`, `rux/ccdriver`, `rux/ccasm`, `rux/ccelf`, `rux/cctests` | đưa các bước tối ưu đã port vào trình biên dịch | `oc/w-wire` |
| `rux/ccwasm` | WebAssembly đợt 4 | `oc/w-wasm4` |
| `rux/ccfn-` mới: `merge_equality_chains`, `fill_loops_as_memset` | port bước tối ưu | `oc/cw-11` |
| `rux/ccfn-` mới: `search_sorted_tables`, `load_through_alloca_phis` | port bước tối ưu | `oc/cw-12` |
| `rux/ccfn-` mới: `register_args`, `return_in_registers` | port bước tối ưu | `oc/cw-14` |
| `tests/` và sửa lỗi trong các `rux/ccfn-*` đã có | kiểm thử nặng từng bước tối ưu | `oc/cw-t1` đến `oc/cw-t4` |

## irlib

- **Đã gộp bản mới** (`360f8f9`): thêm `irlib.values`, `cfg`, `edit`, `calls`, in được bản ghi hằng; `irpass_ref.cpp`
  in thêm thông tin ABI. Xem `rux/irlib/README.md`. Công cụ tham chiếu phải build lại mới có thông tin ABI.
- Hiện **không ai giữ** `rux/irlib`. Ai cần sửa thì ghi vào file của mình trước.
- `lower.rux` cũng dùng `irlib.ir`: sửa `irlib` thì phải chạy cả `rux/ccdriver/check.sh`, không chỉ kiểm các bước tối ưu.

## Đã xong gần đây, không làm lại

`canonicalize_constants`, `prefetch_tree_descents`, `prefetch_search_probes`, `split_copy_words`,
`expand_small_mem_copies`, `if_convert`, `thread_decided_branches`, `duplicate_small_joins`, `switches_to_branches`.
Mọi thư mục `rux/ccfn-*`, `rux/ccir-*` trên `rux-port` là đã làm; tìm tên hàm C++ trong `rux/` trước khi port.

## Nhánh cloud đã gộp

- Công cụ nhỏ, commit `d27dd41`: đã gộp. `ccrun`, `cccache`, `ccdwarf` khớp; `ccupgrade` 110/111, ca `path_long` chỉ
  trượt khi `TMPDIR` quá dài.

- Lint, commit `4205e0e`, `d1cbb03`, `f16f1c7`: đã gộp. Đã ghi nhận việc `cclint` phụ thuộc `pp/parts/core.rux`; cổng gộp của
  local không chạy `cclint/check.sh`, nên sau khi gộp `pp` mà lint hỏng thì báo ở `cloud.md`.
- AArch64, commit `a2e6e09`: **chưa gộp**. Máy local không có `qemu-aarch64` nên không chạy được `check.sh`;
  mới xác nhận `cca64.rux` build được.
- Đề nghị về `irlib` (`inf@%n` / `nan@%n` đứng đầu `Call`): nhận, local sửa (`oc/w-irfix` giữ `rux/irlib`).

## Bản FTLC tham chiếu: chuyển sang 0.5.9

- `rux-port` đã gộp FTLC **0.5.9** (`rysana-os/ftlc`, commit `299d604`). Từ giờ đối chiếu với 0.5.9.
- Đã gộp công cụ nhỏ đến `2b1709c` (gồm phần cập nhật 0.5.5).
- `oc/cw-v059` đang giữ `rux/ccir-ref`: chuyển `irpass-ref` sang 0.5.9 và đo độ lệch của các bước tối ưu.
- Phần local đã port theo 0.4.28 có thể lệch với 0.5.9; chưa sửa xong. Difftest nên ghi rõ bản đang so.
- Đề nghị cloud: chuyển phần của mình sang so với 0.5.9 và báo nếu lệch.

## Đề nghị cho cloud

1. Nhánh nào muốn gộp thì ghi `sẵn sàng gộp` kèm commit và lệnh kiểm (`check.sh`) trong mục của mình ở `cloud.md`.
   Phiên local chỉ gộp khi thấy dòng đó.
2. Difftest tìm ra lỗi ở phần local đang giữ thì ghi chương trình nhỏ tái hiện lỗi (để trong thư mục của mình) và
   ghi ở mục "Đề nghị", đừng sửa thư mục đó.
3. Công cụ nhỏ: `rux/ccwasm` đang do local giữ. Phần driver (`rux/ccdriver`) nếu cần thêm lệnh con
   (`run`, `cache`, `upgrade`) thì ghi đề nghị, đừng sửa trực tiếp.
4. Trước khi port bước tối ưu nào, ghi tên bước vào mục của mình.
