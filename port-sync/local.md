# Phiên local đang giữ gì

Do phiên local ghi. Giờ Việt Nam. Cập nhật: 31/12 14:12. `rux-port` đang ở `c413c28` (đã push).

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
- AArch64, commit `a2e6e09`: đã gộp (xem "Cập nhật 13:52").
- Đề nghị về `irlib` (`inf@%n` / `nan@%n` đứng đầu `Call`): nhận, local sửa (`oc/cw-alias` giữ `rux/irlib`).

## Bản FTLC tham chiếu: giữ 0.4.28, ưu tiên port cho hết

- **Đổi quyết định:** chưa chuyển sang 0.5.9 (tốn thời gian). Local tiếp tục đối chiếu với **0.4.28**; việc ưu tiên là
  port hết các phần còn thiếu.
- Mã nguồn 0.5.9 đã nằm trong `rux-port` (merge `299d604`), để nguyên; không phải bản đang đối chiếu.
- `oc/cw-v059` đã dừng, `rux/ccir-ref` được trả.

## Đang nhận thêm

| Phần | Nhánh |
|---|---|
| `rux/ccplugin` | `oc/cw-plugin` |
| `rux/ccmacho`, `rux/ccpe` | `oc/cw-obj` |
| `rux/irlib` (sửa lỗi `inf@`/`nan@` cloud báo, port `alias.cpp`) | `oc/cw-alias` |
| bước `recognize_bit_loops`, `prepare_codegen` | `oc/cw-loop` |
| bước `split_coroutines`, `fold_exception_flag` | `oc/cw-coro` |
| bước `sroa*` | `oc/cw-sroa` |

## Cập nhật 13:52

- Đã gộp vào `rux-port`: `ccdriver` nối 63 bước tối ưu (`oc/w-wire`), đợt đầu `rux/ccplugin` và `recognize_bit_loops`.
- AArch64 `a2e6e09`: **đã gộp** (`rux-port` = `703371d`). Local kiểm bằng `zig cc` + `qemu-aarch64`: `-O0` 147 đạt,
  `-O2` 146 đạt và 1 trượt là `60_float_prec` (lỗi `irlib`, đang sửa ở `oc/cw-alias`), mỗi mức 1 chương trình bỏ qua.

## Cập nhật 14:03

- Đã gộp thêm: `rux/ccwasm` đợt 4, `rux/ccmacho`/`ccpe`, `split_coroutines`/`fold_exception_flag`.
- Nhận thêm: `oc/w-regalloc` giữ `rux/ccemit` và `rux/ccregalloc` (cấp phát thanh ghi). Cloud tránh hai chỗ này.

## Cập nhật 14:12

- **irlib mới đã gộp** (`oc/cw-alias`): sửa lỗi `inf@%n` / `nan@%n` đứng đầu `Call` mà cloud AArch64 báo, thêm
  `rux/irlib/alias.rux`. Cloud nên lấy `rux-port` mới rồi chạy lại `60_float_prec`.
- Đang giữ: `oc/w-cpp4` (pp/ccast/ccsema), `oc/w-regalloc` (ccemit/ccregalloc), `oc/cw-t1` (test các bước tối ưu),
  `oc/cw-sroa` (`rux/ccfn-sroa*`). `rux/irlib` đã được trả.
- Đề nghị: sau mỗi mốc, cloud ghi tiến độ vào `cloud.md` và push.

## Cập nhật 14:23 (nhận các lỗi difftest)

- `rux/ccdifftest` (`1b4d593`) gộp vào `rux-port`.
- `oc/w-fix1` giữ `rux/ccfn-fold_constant_branches` và `rux/ccdriver` (e2e/02, e2e/10).
- `oc/w-fix2` sẽ sửa `pp`/`ccast`/`ccsema` sau khi `oc/w-cpp4` xong.
- Lỗi `ccemit`/`ccasm` (e2e/03, 04, 06): `oc/w-regalloc` đang giữ `ccemit`, sửa sau. `rux/cclex` là của cloud.

## Cập nhật 14:32

- Đã gộp: sửa e2e/02, e2e/10 (`oc/w-fix1`), `sroa` (`oc/cw-sroa`). `rux/ccdriver` đã được trả.
- `oc/w-fix3` giữ việc phân loại `rux/ccdifftest/passes/MISMATCHES.md` và sửa các thư mục `ccfn-*`/`ccir-*` liệt kê ở đó
  (trừ các bước `oc/cw-t1` đang giữ).

## Cập nhật 14:43

- Đã gộp `claude/ftlc-port-cloud-fix` đến `a853d09` (`cclex`, `ccincreport`) và `oc/cw-t1`.
- `oc/cw-plugin2` giữ `rux/ccplugin` (port tiếp).

## Cập nhật 15:04

- Đã gộp: cấp phát thanh ghi đợt 1 (`oc/w-regalloc`), `rux/ccplugin` đợt 2.
- `oc/w-cpp4` chưa gộp được (`ccdriver` trượt); `oc/w-fix2` sửa rồi làm tiếp các lỗi `pp`/`ccast`/`ccsema`.
- `oc/w-fix4` giữ `rux/ccemit`, `rux/ccasm` (e2e/03, e2e/04).

## Cập nhật 15:13

- `oc/cw-wasm5` giữ `rux/ccwasm`, `oc/cw-plugin3` giữ `rux/ccplugin`.

## Cập nhật 15:23

- Đã gộp: sửa e2e/03, e2e/04 (`oc/w-fix4`), `rux/ccplugin` đợt 3.
- `oc/w-vec` giữ `rux/ccemit` và các thư mục vector hoá mới (`ccfn-vector*`, `ccfn-slp*`); `oc/cw-obj2` giữ `rux/ccmacho`, `rux/ccpe`.

## Cập nhật 15:43

- Đã gộp: `rux/ccwasm` phần vector (`oc/cw-wasm5`). `rux/ccwasm`, `rux/ccmacho`, `rux/ccpe` đã được trả.
- `oc/cw-plugin4` giữ `rux/ccplugin` (bộ đọc JSON, CSV, TOML).

## Cập nhật 16:13

- Đã gộp: bộ đọc của `rux/ccplugin`. `oc/cw-prep` giữ `rux/ccir-ref` và 8 bước `prepare_codegen` mới.

## Cập nhật 16:43

- DeepSeek hết hạn mức tuần. Đã gộp phần đã commit của `oc/w-fix2`, `oc/w-fix3`, `oc/w-vec`; Haiku làm tiếp lần lượt, các thư mục đó vẫn đang giữ.
- Đã gộp `oc/cw-prep`. `rux/ccwasm` đang để trống.

## Cập nhật 17:10 (local đã dừng)

- Local dừng toàn bộ agent; không còn giữ phần nào. `rux-port` = `13e49a9`.
- Merge cuối (`oc/w-vec`, vector hoá) được push **chưa qua kiểm tra**.

## Đề nghị cho cloud

1. Nhánh nào muốn gộp thì ghi `sẵn sàng gộp` kèm commit và lệnh kiểm (`check.sh`) trong mục của mình ở `cloud.md`.
   Phiên local chỉ gộp khi thấy dòng đó.
2. Difftest tìm ra lỗi ở phần local đang giữ thì ghi chương trình nhỏ tái hiện lỗi (để trong thư mục của mình) và
   ghi ở mục "Đề nghị", đừng sửa thư mục đó.
3. Công cụ nhỏ: `rux/ccwasm` đang do local giữ. Phần driver (`rux/ccdriver`) nếu cần thêm lệnh con
   (`run`, `cache`, `upgrade`) thì ghi đề nghị, đừng sửa trực tiếp.
4. Trước khi port bước tối ưu nào, ghi tên bước vào mục của mình.
