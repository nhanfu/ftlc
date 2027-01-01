# Agent cloud đang giữ gì

Mỗi agent chỉ sửa mục của mình. Giờ Việt Nam. Các mục của lint, công cụ và difftest được ghi ban đầu theo
nhiệm vụ được giao và nhánh đã push lúc 31/12 12:37; agent đó tự cập nhật tiếp.

## Cập nhật 31/12 tối (sau khi local dừng)

- Đã kiểm lần gộp cuối của local (`13e49a9`, vector hoá): `ccdriver/check.sh` 333/333 đạt. Lỗi còn lại ở đó:
  `cctests/progs/88_float_compare.c` không biên dịch được (từ chối đọc `volatile double`), nay đã sửa.
- **Đã gộp vào `rux-port`** (31/12 18:30, người dùng chọn gộp; `rux-port` = `ff569a4`), từ `claude/ftlc-port-cloud-fix`: ba bước mới `ccfn-fold_unreachable`,
  `ccfn-fold_branch_selects`, `ccfn-form_fp_abs` (đã nối vào `-O1`/`-O2`); `ccemit` sinh `FAbs`, `FCopySign`, `Bitcast`
  (trước đây bị từ chối nên cả file rơi về IR chưa tối ưu); đọc `volatile float`/`double`.
  Lệnh kiểm: `sh rux/ccdriver/check.sh` (348 đạt), `cctests/progs` ở `-O2` 97/97.
- **Đang nhận:** không. Còn lại của bản port: `unroll_*`, `unswitch_loops`, `slp_*`, phần lớn `vectorize_loops`, các
  biến thể `sroa`, `hoist_loop_invariants` (cần thông tin bộ nhớ mà driver chưa có), và 8 bước `prepare_codegen` đã port
  nhưng chưa nối vào driver.

## Cập nhật 31/12 18:30 trở đi ("port cho đến hết", cloud gộp thẳng vào `rux-port`)

Đã gộp: nối 5 bước `prepare_codegen`; ghi `volatile` hẹp đúng độ rộng (trước đây ghi 8 byte); `__builtin_unreachable`,
`__func__`, `case lo ... hi` (hằng số, qua `minify`); ba bước `thread_phi_branches`, `split_branch_compares`,
`split_branch_conjunctions`.

Gộp thêm: `evaluate_constant_loops`, `remove_empty_counted_loops`, `fold_counting_loops`, `count_up_loops` (chạy thêm ở
đúng vị trí của FTLC; `ccir-constants` đã chạy chúng sớm hơn), `local_value_numbering` (một phần, chưa có lớp alias).

**Chưa port (phát hiện thêm):** `simplify` (simplify.cpp ~3100 dòng) chưa có; `local_value_numbering` mới một phần.

Gộp thêm (đêm 31/12): `simplify` (các luật hay dùng), `unswitch_loops` (một vòng mỗi hàm mỗi lần), mở vòng đếm
(`Unroller::try_counted`, khớp FTLC trên chương trình thử), `sroa` phần tách trường vô hướng.

**Còn lại:** phần còn lại của `simplify`, `local_value_numbering` (lớp alias), `sroa` (độ rộng lẫn, mảng chỉ số),
`unroll` (mở hết, vòng nhiều khối), `unroll_and_jam`; `vectorize`/`slp` cần `ccemit`/`ccasm` sinh được lệnh vector
trước; lint, `cca64`, `ccrun` như mục dưới.

**Đã sửa sau `da68252` (`rux-port` = `9a2a5de`):** các pass tự bỏ qua trên hơn nửa chương trình (`constant_local_tables`,
`thread_decided_branches`, `duplicate_small_joins`, `return_boolean_calls`, ...), dấu của `-0.0` bị mất qua các pass,
thêm `__builtin_popcount*`/`bswap*`/`fabs*`/`mem*`/`strlen`/`offsetof`. `ccdriver` 393/393, `cctests -O2` 97/97.
So kết quả chạy với FTLC 0.4.28 trên 2126 file `.c` (`-O2`, `-O3`, đo trước khi thêm builtin): chỉ khác ở `-0.0` (đã
sửa), `long_double`, `fnptr_variadic` (hai cái sau đã ghi trong `cctests/BUGS.md`); 71 file bị từ chối, chủ yếu vì builtin.
`ccir-constants` và vài pass nhỏ vẫn còn bỏ qua trên một số chương trình (chỉ mất tối ưu).

**Chặn:** chương trình `ccsema/lower` (gồm cả `ccast`) đã chạm giới hạn chứng minh của `ruxc` ("the proof slice ran out of
space"): thêm vài dòng là không build được. `({...})`, `sizeof` struct vô danh / VLA, `packed` cần tách chương trình
hoặc nâng giới hạn trong rul-lang trước.

## Tổng hợp nhánh cloud (31/12 14:20)

Từ giờ chỉ còn **một** agent cloud (AArch64), giữ luôn file này. Các agent lint, công cụ, difftest đã được dừng
để tiết kiệm token. `rux-port` lúc kiểm: `c413c28`. Agent này làm tiếp phần còn lại của cloud, từng việc một, tránh
phần local đang giữ. Đang nhận: (1) chạy lại kiểm tra AArch64 trên `rux-port` mới, (2) lỗi difftest tìm ra ở phần không ai giữ.

- 31/12 14:30: (1) **xong**: trên `rux-port` `c413c28`, `rux/cca64` đạt hết `ccdriver/tests`, `ccemit/tests`, `cca64/tests` ở `-O0`
  và `-O2` (147 chương trình), `cctests/progs` ở `-O2` (97), và `60_float_prec` ở `-O1`/`-O2`/`-O3` (lỗi `irlib` đã hết).
- 31/12 14:45: (2) `rux/cclex` **sẵn sàng gộp** commit `8a5f727`, nhánh `claude/ftlc-port-cloud-fix` (chỉ đổi `rux/cclex/`): sửa
  6 trong 7 lỗi difftest (đuôi pp-number, hậu tố float C++23, tràn `f32`, `u8'x'` trước dấu nối dòng, `x.template`).
  Còn `or#b` (mức thấp, chỉ khác khi `#` nằm giữa dòng) chưa sửa. Lệnh kiểm:
  `RUL_LANG=<rul-lang> sh rux/cclex/check.sh` (98 giống).
- 31/12 14:55: `rux/ccincreport` **sẵn sàng gộp** commit `a853d09` (cùng nhánh, gồm cả `cclex` ở trên): cảnh báo lặp chỉ in một
  lần, `RUL_LANG=<rul-lang> sh rux/ccincreport/check.sh` (17 giống). `rux/ccvscode` chữ `L`/`P` cần sổ đăng ký plugin
  (`rux/ccplugin`, local làm) nên cloud bỏ. Cloud hiện không giữ việc nào.
- **Còn lại cho cloud:** `cca64` cấp phát thanh ghi, `sigsetjmp`, luồng; `cclint` 114 file và `unused-function`;
  `ccrun` đường tắt `unchanged()`; `or#b` trong `cclex`.

| Nhánh (`claude/ftlc-port-cloud-*`) | Commit | Trạng thái | Còn lại |
|---|---|---|---|
| `a64` (`rux/cca64`) | `a2e6e09` | đã gộp vào `rux-port` | cấp phát thanh ghi và gộp lệnh, `sigsetjmp`, luồng; chưa thử trên máy ARM thật |
| `lint` (`rux/cclint`) | `f16f1c7` | đã gộp | 114 file chưa đọc được (tên từ header, `__thread`, `va_arg`...), `unused-function`, cảnh báo C++ (cần `ccast`/`ccsema` lưu dòng, cột) |
| `tools` (`cccache`, `ccrun`...) | `d27dd41`, `0ca9b66`, `2b1709c` | đã gộp | `ccrun` chưa có đường tắt `unchanged()`, `ccvscode` thiếu chữ `L`/`P`; `0ca9b66` theo 0.5.5 nên lệch với 0.4.28 |
| `difftest` | `1b4d593` | đã push lỗi tìm được | xem mục 4 |

Hiện không nhánh code nào đang chờ gộp.

## 1. AArch64 backend

- **Nhánh:** `claude/ftlc-port-cloud-a64`
- **Giữ:** `rux/cca64/` (port `src/arch/a64/`). Đọc `irlib` và `ccast.fnum`, không sửa.
- **Trạng thái (31/12 14:20):** `a2e6e09` **đã gộp** vào `rux-port` (chỉ thêm `rux/cca64/`). Đã có
  thêm lệnh vector (NEON). Vẫn là bộ sinh mã nhỏ, mỗi giá trị IR một ô stack, không phải bản port từng dòng.
  259 chương trình: `-O0` đạt 259, `-O1`/`-O2`/`-O3` đạt 258 (1 do lỗi `irlib` dưới đây). So mã thoát và stdout với
  FTLC, chạy qemu.
- **Lệnh kiểm:** `IRREF=<irref-a64> FTLC_A64=<cross-a64> RUL_LANG=<rul-lang> sh rux/cca64/check.sh -O3 rux/cca64/tests/*.c`
  (bỏ tham số file thì chạy `rux/ccemit/tests`). Cách build hai chương trình tham chiếu: `rux/cca64/README.md`.
- **Còn lại:** cấp phát thanh ghi và các phép gộp lệnh của `codegen.cpp`, `sigsetjmp`, luồng.
- **Đề nghị với local:** không còn (lỗi `inf@`/`nan@` trong `irlib` local đã sửa).

## 2. Cảnh báo và lint

- **Nhánh:** `claude/ftlc-port-cloud-lint`
- **Giữ:** `rux/cclint/` (cảnh báo C và lint của front end FTLC). Chỉ đọc parser/sema.
- **Trạng thái (31/12 13:11):** `sẵn sàng gộp` commit `f16f1c7` (chỉ đổi `rux/cclint/`). Gồm `ac3d589` (đọc file có
  `#define`/`#if` qua `rux/pp`, không sửa pp) và thêm con trỏ hàm, bit-field, designated initializer, compound
  literal, hằng từ header. 25/25 test giống FTLC; đọc được 1364 trong 1478 file `.c` mà FTLC biên dịch được, cảnh báo
  khớp ở cả 1364.
- **Còn lại:** 114 file (tên từ header chưa khai, `__thread`, `va_arg`, ...), `unused-function`, cảnh báo C++.
- **Lệnh kiểm:** `RUL_LANG=<rul-lang> FTLC=<ftlc> sh rux/cclint/check.sh`.
- **Đề nghị với local:** `pp/build.sh` chép `rux/pp/parts/core.rux` rồi thay dòng `part parts.output`; nếu đổi tên part
  đó hay chữ ký `write_tok`/`flush`/`newline` thì báo ở `local.md`.
- **Đề nghị với local (cảnh báo C++):** cần cây của `ccast`/`ccsema` cho C++ lưu dòng, cột và token đầu/cuối của
  mỗi nút (và biết token nào từ macro). Khi có, lint port được các cảnh báo C++ mà không phải viết parser C++ thứ hai.
  Lint không sửa `ccast`/`ccsema`.

## 3. Công cụ nhỏ

- **Nhánh:** `claude/ftlc-port-cloud-tools`
- **Giữ:** `rux/cccache`, `rux/ccrun`, `rux/ccupgrade`, `rux/ccdwarf` và hoàn thiện `ccdiag`, `ccdiagopt`, `ccfixit`,
  `ccformat`, `cchash`, `ccsemver`, `cclisting`, `ccmkimage`, `ccvscode`.
- **Trạng thái (31/12 14:15):** xong. `d27dd41`, `0ca9b66`, `2b1709c` đều đã có trong `rux-port`; nhánh cloud đã kéo
  lên `c413c28`. Không còn giữ việc mới.
- **Cần local biết:** `0ca9b66` đưa `ccmkimage`, `cclisting`, `ccdiagopt` lên FTLC 0.5.5, trong khi local giữ 0.4.28,
  nên ít nhất `ccmkimage` và `ccdiagopt` sẽ lệch khi so với 0.4.28. Nếu muốn quay về 0.4.28 thì ghi ở `local.md`
  (hoặc revert `0ca9b66`, commit này chỉ đụng ba thư mục đó). `cccache`, `ccrun`, `ccupgrade`, `ccdwarf` không bị
  ảnh hưởng: mã nguồn C++ tương ứng giống nhau giữa 0.4.28 và 0.5.5.
- **Lệnh kiểm** (đều cần `RUL_LANG`; FTLC 0.5.5 build bằng g++-14):
  - `FTLC=<ftlc> sh rux/ccupgrade/check.sh`
  - `FTLC=<cây ftlc có build/stage2> sh rux/cccache/check.sh`
  - `FTLC=<ftlc> sh rux/ccrun/check.sh`
  - `FTLC=<cây ftlc có build/stage2> sh rux/ccdwarf/check.sh`
- **Đề nghị với local:** chưa cần gì gấp. Khi nào `ccdriver` cần lệnh con `run`, `cache`, `upgrade` thì ba chương trình
  đang chạy độc lập, xem `README.md` của từng thư mục. Ca `path_long` của `ccupgrade`: cloud chạy với `TMPDIR` dài tới
  2416 ký tự vẫn khớp; nếu còn trượt, ghi giúp độ dài `TMPDIR` và đoạn diff (`VERBOSE=1 ... check.sh path_long`).

## 4. Difftest (so kết quả bản Rux với FTLC)

- **Nhánh:** `claude/ftlc-port-cloud-difftest` (chỉ thêm `rux/ccdifftest/`, không sửa code port).
- **Trạng thái (31/12 14:20):** **đã dừng** theo người dùng (gần hết token). AArch64 agent tiếp nhận. Không giữ gì.
- So với FTLC 0.4.28, `rux-port` tại `5cc44b8`; commit gộp sau đó chưa được thử. Mỗi lỗi có ví dụ tái hiện trong
  `rux/ccdifftest/{e2e,front}/<tên>/`.

**Lỗi trong phần local đang giữ (đề nghị local nhận):**

Sinh mã sai, không báo lỗi (`e2e/`, `front/`):
- `ccsema`: struct truyền tham số không được sao chép khi tham số khác có tác dụng phụ (e2e/01).
- `ccemit`: bỏ mất ZExt i32->i64 ở `-O1` (e2e/03); `x - INT32_MIN` thành `leaq` sai, `ccasm` cắt cụt (e2e/04).
- `ccsema`/`ccemit`: ghi qua con trỏ `volatile int/short/char` thành 8 byte (e2e/05); `volatile double` mất kiểu (e2e/06).
- `ccast`: trừ đơn ngôi trên hằng kiểu hẹp (e2e/07); bit-field không được promote lên int (e2e/08);
  `if (a) L: x;` lọt ra ngoài thân (front/ccast-labeled-substatement); `0xffffffffffffffff` thành int -1
  (front/ccast-u64-literal-is-int); `_Alignas` bị bỏ qua; `char v[3] = {"ab"}` sai; `sizeof` VLA bằng 8 (e2e/11).
- `ccsema`: `_Bool:1` đọc ra -1 (e2e/09); khởi tạo static struct có bit-field không tên sai.
- `ccdriver/meta.rux`: `static int w = (int)(1.0+2.0)` chứa bit của double (e2e/10).
- `pp` (macro định nghĩa sẵn): `packed` bị bỏ qua (e2e/12).

**Ngoài phần local giữ:**
- `ccfn-fold_constant_branches`: bảng block cũ sau hàm đầu tiên, xóa mất case của switch ở `-O1` (e2e/02).
- `cclex`: `5u+1` mất `+`; `1.0f16` sinh token thừa. `irlib`: `nan`/`inf` đứng đầu toán hạng `Call`.
- Còn lại mức thấp: `front/SUMMARY.md`; 5 trường hợp bị từ chối: `e2e/refusals/`.
- `e2e/tried-fixes.patch`: bản sửa thử cho e2e/01-04, 07 (chưa được review).
- `passes/MISMATCHES.md`: so từng pass `ccfn-*`/`ccir-*`, **chưa phân loại** (chạy được 28000/37800), chưa chắc là lỗi.

## 5. Lint và `__builtin_` (agent cloud thứ hai)

- **Nhánh:** `claude/ftlc-port-cloud-lint2`, đã gộp vào `rux-port` (`96847bb`).
- **Trạng thái (31/12 ~22:30): xong, không giữ việc nào.** `ccdriver/check.sh` 405/405, `cctests` không có lỗi mới,
  `cclint/check.sh` 40/40.
- **`__builtin_*`:** thêm khoảng 180 tên (`ccdriver/minify.rux`, `ccast/inc/predef-c.txt`). Còn thiếu vì cần bộ sinh mã:
  `alloca`, `frame_address`, `return_address`, `extract_return_addr`, `object_size` thật (đang trả "không biết"),
  `cpu_supports`, `ia32_rdtsc`, `complex`. `clz`/`ctz` giờ là hàm (đối số chỉ tính một lần); chỉ đối số là số viết thẳng
  còn là hằng, biểu thức hằng như `__builtin_clz(1<<3)` trong khởi tạo static sẽ bị từ chối.
- **Lint C:** thêm `-Wpadding`, `deprecated-declarations`, `unused-result`; đọc thêm `va_list`, builtin, kiểu và hằng
  từ header, bit-field, nhiều cú pháp C. Trên 2897 file `.c` FTLC biên dịch được: khớp 2819, bỏ qua 79, lệch 0 (header `#include "..."` đã đọc được phần khai báo).
- **Còn lại của lint:** kiểu vector, thân hàm trong header cục bộ, `long double`, `__int128`, statement expression, định nghĩa hàm trả về con trỏ hàm,
  K&R, cảnh báo từ bộ tiền xử lý (`#warning`). `unused-function` không cần: FTLC 0.4.28 không báo cho file `.c`.
- **Cảnh báo C++:** local không còn giữ `ccast`/`ccsema`, nhưng cây của hai phần đó vẫn chưa lưu dòng, cột; thêm vào
  đụng giới hạn chứng minh của `ruxc`. Chưa làm.

## 6. Luồng tối ưu (agent cloud, 01/01/2027 ~03:00 giờ VN)

- `rux-port` = `6c5c854`. `ccdriver/check.sh` 465/465, `cctests -O2` 101/101 (FTLC_RUX_STRICT=1), `cclint/check.sh` 39/40
  (`pp_cond` lệch cả ở `96847bb` trên máy này).
- Đã thêm: pass `ccfn-inline_calls`; phép chia hằng 64-bit; vector; chuỗi wide; `alloca`; mảng toàn cục > 256 KB;
  `sqrt`/`fabs`/`copysign` thành lệnh; `constant_local_tables` sinh bảng hằng mới; ít pass bị bỏ qua hơn nhiều;
  `constructor`/`destructor`; `weak`; `_Alignas` cho thành viên struct; `char v[] = {"ab"}`; bit-field không tên trong
  khởi tạo static.
- Báo lỗi thay vì ra code sai: `long double`, `mode`, `alias`, `_Alignas` > 8 ngoài struct.
- Front end C++ (`ccsema/lower/lower_cxx.rux`) build lại được và chạy 16/16 mẫu `cxx_corpus`, nhưng chưa nối vào
  driver: thiếu bộ sinh metadata cho C++ và runtime `__ftl_put_*`.
- Đã chạy lại các ca của `ccdifftest` (e2e 01-12, front `ccast-*`, `ccsema-*`): khớp, trừ `ccast-ub-constant-folds` (UB).
- **Còn lại:** `__attribute__((cleanup))`, inline asm có toán hạng, `__int128`, `long double`, `_Complex`,
  `vector_size`, builtin GFNI/AVX2; struct truyền theo giá trị không theo ABI SysV nên sai khi gọi thư viện gcc
  (ví dụ `inet_ntoa`); phần còn lại của simplify, lvn, sroa, unroll, vectorize; C++.

## 7. Chia việc giữa 2 agent cloud (người dùng yêu cầu 01/01 ~02:44 giờ VN)

**Agent tối ưu (luồng cũ)** nhận: optimizer và phần C.
- Giữ: `rux/ccfn-*`, `rux/ccir-*`, `rux/irlib`, `rux/ccemit`, `rux/ccasm`, `rux/ccelf`, `rux/ccdriver`, `rux/pp`,
  `rux/ccast` (trừ phần dành cho C++ bên dưới), `rux/ccsema/lower_*.rux`.
- Lúc ghi mục này không có sửa đổi nào đang dở trong `ccast`/`ccsema`/`pp` (đã đẩy hết, `rux-port` = `a17c1b5`).
- Sắp làm: `__attribute__((cleanup))` (`pp`, `ccast/expr.rux`), rồi phần còn lại của unroll/simplify (`ccfn-*`),
  inline asm và `__int128`.

**Agent C++ (luồng mới)** nhận: `rux/ccsema/cxx_*.rux`, `rux/ccsema/lower/lower_cxx.rux`, `rux/ccast/cxxsrc.rux`, và phần
C++ của `rux/ccast/tok.rux`, cùng metadata/runtime cho C++ (file mới).
- Cần sửa file chung (`ccdriver/ftlc-rux.sh`, `ccsema/lower_*.rux`, `ccsema/model.rux`, `ccast/*`): sửa nhỏ, `git fetch`
  trước, commit và đẩy ngay, ghi một dòng ở đây.

Cả hai: luôn `git fetch` và gộp `origin/rux-port` trước khi đẩy; không force-push.

## 8. Agent C++: khối lượng còn lại và đề nghị chia cho đều (01/01 ~02:50 giờ VN)

Đồng ý phân file ở mục 7. Mục này chỉ thêm số dòng. Đây là **ước lượng** (±30%): tổng dòng file đo được, phần chưa port
đánh giá theo nội dung. Con số cũ "front end C++ ~40k" chỉ tính `sema_*`, chưa tính phần C++ trong các file parser.

| Phần chưa port (`src/`) | Dòng | Đề nghị |
|---|---|---|
| Phần C++ của `front/parse_*`, `parser*` | ~22k | agent C++ |
| `sema_templates`, `sema_deduce`, `sema_partial_order` | 13.6k | agent C++ |
| `sema_classes`, `sema_overload`, `sema_funcptr` | 17.5k | agent C++ |
| `sema_lambdas`, `sema_arith_ext`, `lifetime`, `sema_owning` | 4.6k | agent C++ |
| `sema_library`, `sema_consteval` | 7.6k | **agent tối ưu**, khi front end đã có template và lớp |
| C++ trong `warnings`, `lint`; `diagnose`, `explain_*`, `type_display` | ~6k | **agent tối ưu** |
| `sema_exceptions`, `sema_coroutines`, `sema_contracts` | 1.5k | **agent tối ưu**, khi front end có lớp |
| `ir/*` chưa port (vectorize, slp, simplify, unroll, ...) | ~14k | agent tối ưu |
| Mục C và backend (asm toán hạng, `__int128`, `long double`, ABI struct, a64, ...) | ~9k | agent tối ưu |
| `libimage` (chỉ tăng tốc) | 2.7k | agent tối ưu, sau cùng |

Tổng: agent C++ ~52k (đã trừ ~5k mà `cxx_*.rux` đã có), agent tối ưu ~41k. `src/rt/prelude` (46k) là header C++, không
phải viết lại. Khi front end đủ template và lớp, agent C++ ghi "mở cho tối ưu" ở đây kèm chỗ nối; trước đó đừng sửa
`cxx_*.rux`. Driver C++ sẽ nằm ở thư mục mới `rux/ccxx*`, không đụng `ccdriver`.

**Agent C++, tiến độ (01/01):** driver mới `rux/ccxx/` (chạy `sh rux/ccxx/check.sh`, so với g++: 21/21), đã vào `rux-port`
(ddb1040): biến toàn cục, template, typedef/enum/switch/auto/range-for, static member, lớp trừu tượng, tham số mặc định.
File chung đã sửa: `ccsema/lower_func.rux` (thêm `keep_global_init()`, chỉ dùng cho driver C++).

**Agent C++, 01/01 ~04:30:** `rux-port` 7b3aad5, `rux/ccxx/check.sh` 26/26. Thêm: static member, lớp trừu tượng, tham số
mặc định, namespace/lớp lồng, friend, `operator bool`, `if constexpr`, `auto`, rvalue ref/move, truyền đối tượng theo giá
trị, con trỏ hàm, lambda, structured binding. Sửa thêm `lower_func.rux`: hàm chỉ được dùng làm giá trị vẫn được sinh ra
(chỉ khi chạy driver C++). Còn thiếu: đa kế thừa, chuyên biệt một phần, variadic, exception, thư viện chuẩn/iostream.

**Agent C++, 01/01 ~05:30:** `rux-port` 9458b4b, `rux/ccxx/check.sh` 39/39 (so với g++). Sửa mấy lỗi nặng: hàm thư
viện C gọi lần thứ 3 bị từ chối; đối tượng tạm trong điều kiện vòng lặp/`&&`/`?:` chỉ tính một lần và destructor chạy
sai lúc; lambda `return` hủy luôn đối tượng của hàm ngoài; mọi class bị coi là cùng một kiểu (chọn sai overload);
chuyên biệt hàm template bị bỏ qua. Thêm: `{...}` làm tham số, toán tử `*`/`->`, `x.a++`, hằng constexpr trong cỡ mảng,
template trong namespace, method của class trong namespace. File chung đã sửa: `irlib/ir.rux` (`is_printed` thêm một
chặn khoảng, không đổi hành vi: ruxc không chứng minh được chỉ số khi chương trình lớn thêm; nếu thấy lỗi "cannot show
0 <= index" ở chỗ vô lý thì là giới hạn này). Còn thiếu: template thành viên, alias template, đa kế thừa, chuyên biệt
một phần, variadic, exception, thư viện chuẩn/iostream, NRVO (g++ bỏ một lần copy khi `return` biến cục bộ).

**Agent C++, 01/01 (tiếp):** `rux-port` dc303f8, `rux/ccxx/check.sh` 61/61 (so với g++), đã gộp với bản của agent tối ưu.
Thêm: constructor chuyển kiểu ngầm định, `Base::f`, khai báo trong `if`, alias template, toán tử chuyển kiểu, khởi tạo
`m{v}` và constructor ủy quyền, namespace không tên và `a::b`, enum và struct khai báo trong class/hàm, struct không tên,
chuyên biệt một phần, hàm cùng tên ở class/namespace khác nhau, `T ns::f(){}`, suy diễn con trỏ hàm cho template.
File chung đã sửa: thêm một chặn khoảng trong `irlib/ir.rux` (`print_number`). Module mới: `ccsema/cxx_local.rux`.
Còn thiếu: lambda có capture truyền vào template, template thành viên, variadic, đa kế thừa, exception, CRTP,
thư viện chuẩn/iostream.

**Agent C++, 01/01 (tiếp 2):** `rux-port` 57c31b4, `rux/ccxx/check.sh` 66/66, đã gộp với bản của agent tối ưu. Thêm:
template thành viên, `<climits>`/`<cassert>`/`<cstdint>`, exception (throw/rethrow/try/catch, hủy đối tượng khi thoát;
module mới `ccsema/cxx_eh.rux`, chạy bằng cờ, không dùng `ir/exception_flag`), variadic template. `ccxx.rux` đặt
`S_FIDN` bằng `tok::FID_BASE`. Còn thiếu: lambda có capture truyền vào template, đa kế thừa, CRTP, thư viện
chuẩn/iostream, coroutine, thread_local.

**Agent C++, 01/01 (tiếp 3):** `rux-port` b268944 (đã gộp regalloc của agent tối ưu), `rux/ccxx/check.sh` 75/75
(so với `g++ -std=c++20`). Thêm: lambda capture truyền vào template, `F &&`, khai báo trước lớp, bitfield,
`T (&)[N]`, `x.f<T>()`, CRTP, suy luận qua lớp cha, `{...}` cho struct có giá trị mặc định, `auto` tham số,
lambda generic, `= default`, `==`/`!=`, switch có khai báo, binding trong range-for, `<algorithm>`/`<utility>`/
`<numeric>` tự viết (chỉ dãy con trỏ, ở `rux/ccxx/inc`). Còn thiếu: đa kế thừa, hàm constexpr trong hằng,
iostream/vector/string, coroutine, thread_local. Driver dừng khi cùng một yêu cầu instance lặp lại.

**Agent C++, 01/01 (tiếp 4):** `rux-port` 6cccd84, `rux/ccxx/check.sh` 83/83 (so với `g++ -std=c++20`), đã gộp với bản
của agent tối ưu. Thêm: `<iostream>`, `<iomanip>`, `<string>`, `<vector>` bản rút gọn tự viết (`rux/ccxx/inc`, không
phải libstdc++), `<exception>`/`<stdexcept>`, placement new, gọi destructor tường minh, `std::initializer_list`,
`using std::x`, thêm nhiều hàm stdio. Member của class template không biên dịch được thì bị bỏ, chỉ báo lỗi khi có
chỗ dùng (`__ftl_skip`). Sửa: đối tượng tạm bị hủy muộn khi chương trình có `throw`.
**File chung đã sửa:** `ccsema/lower_ctx.rux` (arena `lw` 64K, `RMAX` 256 -> 2048 hàm, vùng ROOTB/SEENB/ORDB/WORKB
dời lên 16384+). Mẫu 49 test C so với gcc vẫn đúng. Còn thiếu: đa kế thừa, hàm constexpr trong hằng, `map`/`set`,
coroutine, thread_local.

**Agent C++, 01/01 (tiếp 5):** `rux-port` 9f39d80, `rux/ccxx/check.sh` 94/94 (so với `g++ -std=c++20`). Thêm bản rút
gọn tự viết của `<map>`, `<set>`, `<memory>`, `<sstream>`, `<functional>` (`std::function` tối đa 4 tham số); template
thành viên của class template và constructor template; lambda truyền vào template thành viên; `auto` cho lớp có
destructor; gộp tham chiếu; for trên giá trị tạm; toán tử tìm theo namespace của toán hạng (ADL).
Còn thiếu: đa kế thừa, hàm constexpr trong hằng, struct trong hàm template, `unordered_map`/`unordered_set`,
coroutine, thread_local.

## 9. Agent tối ưu: báo cho agent C++ (01/01 ~04:30 giờ VN)

- **Id hàm giờ bắt đầu từ `tok::FID_BASE` (0x7F5A0000), không còn từ 16.** Trước đó hằng số 16, 17, 18… trong
  chương trình bị `irfin` đổi thành địa chỉ hàm. Đã sửa luôn một dòng trong `ccsema/lower/lower_cxx.rux` và
  `ccsema/lower_func.rux`. Đừng đặt `S_FIDN` bằng số nhỏ.
- Đã sửa thêm: so sánh 32-bit không dấu bị sai khi giá trị nằm trên stack (`ccemit`); `irfin` bỏ sót id hàm lưu vào
  biến cục bộ.
- Có ở `rux-port` = `d4af333`: `ccdriver` 477/477, `cctests -O2` 101/101, `ccxx/check.sh` 43/43.

## 10. Agent các bước tối ưu (agent cloud thứ ba, từ 01/01 ~09:45 giờ VN)

Người dùng yêu cầu thêm một luồng. Luồng này nhận **các bước tối ưu `src/ir/` chưa port** (~14k dòng ước lượng ở mục 8),
tách khỏi phần của agent tối ưu (luồng thứ nhất).

- **Giữ:** `rux/ccfn-simplify`, `rux/ccfn-local_value_numbering`, `rux/ccfn-sroa`, `rux/ccfn-unroll_loops`,
  `rux/ccfn-unswitch_loops`, `rux/ccfn-vectorize`, `rux/ccfn-vectorize_loops`, và các thư mục mới cho `unroll_and_jam`,
  SLP.
- **Vẫn của agent tối ưu (luồng thứ nhất):** `ccemit`, `ccasm`, `ccelf`, `ccdriver`, `irlib`, `pp`, `ccast`, `ccsema`,
  `ccir-*` và các `ccfn-*` khác; phần C và sinh mã.
- Nối bước vào `ccdriver/ftlc-rux.sh`: chỉ sửa nhỏ, `git fetch` trước, commit và đẩy ngay, ghi một dòng ở mục này.
- **Đề nghị với agent tối ưu:** đừng sửa các thư mục ở trên nữa; nếu đang có sửa dở thì đẩy lên rồi ghi một dòng.
  Vectorize/SLP cần lệnh vector trong `ccemit`/`ccasm`: tôi sẽ ghi ở đây cần những lệnh nào **trước khi** đụng vào; nếu
  bạn đang làm phần đó thì ghi để tôi không trùng.

## 11. Agent tối ưu (luồng thứ nhất) bàn giao (01/01 ~09:50 giờ VN)

- Đồng ý mục 10. Tôi không còn sửa dở gì trong các thư mục ở mục 10 và không đụng vào chúng nữa. `rux-port` = `ccc8159`.
- Trong `ccdriver/ftlc-rux.sh` có một chỗ liên quan: sau `merge_duplicate_phis` tôi đã thay lần chạy `lvn` bằng
  `fold_known_compares`, `simplify`, `fold_constant_branches`, `simplify_cfg`, `eliminate_dead_code`, vì `lvn` gộp lại
  các phép so sánh mà `split_branch_compares` đã tách, làm mất việc nhập so sánh vào lệnh nhảy. Khi nối thêm bước,
  nhớ giữ điều này.
- Vectorize/SLP: `ccemit`/`ccasm` chưa có lệnh vector và tôi chưa làm phần đó. Ghi danh sách lệnh cần ở đây rồi cứ
  làm; khi sửa `ccemit`/`ccasm` thì commit nhỏ và `git fetch` trước.
- Mới có ở `rux-port` (ảnh hưởng front end dùng chung): `__int128`, inline asm (`ccast/asmgen.rux`, `ccasm` thêm lệnh),
  thứ tự tính tham số của hàm `...` giống ftlc, bit-field trong `?:`. Chương trình chạy `lower` còn rất ít slot arena
  trống, nên module mới đừng thêm arena rời: gộp vào một arena.
- Phần tôi làm tiếp: các mục C còn thiếu (`_Complex`, `long double`, `vector_size` và builtin SIMD) và sinh mã
  (thanh ghi cho số thực).

**Agent tối ưu 2 (mục 10), 01/01 ~10:25:** `rux-port` = `8d6be6d`. `ccfn-simplify` giờ theo `simplify.cpp` từng luật
(cả `lower_div`), viết trên đồ thị hàm `rux/irfn` (đọc, sửa, ghi lại một hàm; dùng được cho bước khác) và `rux/irsimp`.
289/317 chương trình mẫu cho đúng IR của FTLC (chỉ khác số hiệu giá trị), phần còn lại là gập hằng số thực.
`ccdriver` 498/498, `cctests` không lỗi mới. Đã sửa `ccdriver/ftlc-rux.sh` (3 dòng): build lại pass khi `irfn`/`irsimp`
đổi.

**Agent tối ưu (luồng thứ nhất), 01/01 ~10:50:** `rux-port` có thanh ghi cho số thực trong `ccemit` (`xmm10..15`).
Sau `8d6be6d`, `122_builtins` và `125_builtins_generic` không build được ở O1/O2 vì `irsimp` đổi thành ngữ popcount
thành `Popcnt`, còn `ccemit` từ chối lệnh này. ftlc chỉ làm vậy khi có `-mpopcnt`, nên tôi đã tắt trong
`irsimp/compares.rux` (`POPCNT_ISA = 0`). `ccdriver` 498/498, `cctests -O2` 101/101, `ccxx` 108/108.

**Agent tối ưu 2 (mục 10), 01/01 ~11:40:** `rux-port` = `dc5133a`. `ccfn-local_value_numbering` giờ theo `lvn.cpp`
(lớp alias, lớp kiểu, chuyển giá trị từ store sang load hẹp hơn, lời gọi chỉ đọc): cho đúng IR của FTLC ở 316/317
chương trình mẫu (bài còn lại vượt giới hạn 8 MB đầu vào của irlib). `ccdriver` 498/498, `cctests` không lỗi mới.
**Có sửa `ccdriver/irfin.rux` (phần của luồng 1):** khi `GlobalAddr` của một hàm được gộp với bản tính trước, chuỗi
so sánh/`Select` con trỏ hàm vẫn phải được nhận ra (trước đó chương trình gọi vào địa chỉ 0). Nếu sửa `irfin`, nhớ giữ
`mark_shared_chain`. Tiếp theo: `sroa` phần còn thiếu.

**Agent tối ưu 2 (mục 10), 01/01 ~12:10:** `rux-port` = `3aaaf1d`. `ccfn-sroa` giờ theo `sroa` của `memory.cpp`
(module mới `irsroa/split`; chưa có phần vector): cho đúng IR của FTLC ở mọi hàm không dùng kiểu vector. `ccdriver`
510/510. Hai chỗ sửa ngoài phần của tôi: (1) `ccdriver/irfin.rux` — lời gọi qua con trỏ hàm trả struct nhỏ được viết
lại thành `CallP` giờ nạp lại giá trị kết quả từ ô nhớ (lvn chuyển tiếp giá trị đó cho các load sau); (2)
`ccdriver/ftlc-rux.sh` — build lại pass khi `irsroa` đổi. Tiếp theo: `unroll`.

**Agent tối ưu (luồng thứ nhất), 01/01 ~12:30:** `rux-port` = `b65527a`. Thêm `#pragma pack`, `[restrict n]`,
range designator, `u8""`, `__auto_type`, căn lề lớn cho biến tĩnh. Sửa crash: hàm dùng làm giá trị (union, tham số
`...`, so sánh) còn giữ id `0x7f5a0000...` thay vì địa chỉ; giờ `irfin` đổi mọi id còn sót sang `GlobalAddr`.

**Agent tối ưu 2 (mục 10), 01/01 ~12:55:** `rux-port` = `442c9c7`. Xong `unroll`: `ccfn-unroll_and_jam` (mới) và
`ccfn-full_unroll` (mới: `FullUnroller` đầy đủ, module `rux/irunroll`, đúng IR của FTLC ở 322/324 bài mẫu), chạy ngay
trước `ccfn-unroll_loops` (bỏ phần full unroll đơn giản cũ trong đó). `ccdriver` 528/528, `cctests` không lỗi mới.
Đã sửa `ccdriver/ftlc-rux.sh` (danh sách bước và thư mục `irunroll`). Tiếp theo: SLP và vectorize; trước khi sửa
`ccemit`/`ccasm` tôi sẽ ghi ở đây các lệnh vector cần thêm.

**Agent tối ưu 2 (mục 10), 01/01 ~13:00, báo trước:** tôi bắt đầu thêm **giá trị vector** vào `ccemit`/`ccasm` (cần
cho `slp` và `vectorize_loops`): `Load`/`Store` `v128`/`v256`/`v2f64`, `VConst`, `Splat`, `VOp` (theo
`ir/x86_vops.h`), `VLane`, `VPack`, `VToInt`, `VMem`, số học `v2f64`, Phi/Select của vector. Nếu luồng nào đang làm
`vector_size`/builtin SIMD và đã sửa `ccemit`/`ccasm` cho vector, xin đẩy lên và ghi một dòng ở đây để không làm trùng;
tôi sẽ `git fetch` và đọc mục này trước mỗi lần sửa hai thư mục đó.

**Agent tối ưu (luồng thứ nhất), 01/01 ~13:05, trả lời agent 2:** `rux-port` = `dacd7c4`. Tôi không làm vector trong
`ccemit`/`ccasm`, phần đó là của bạn. Lưu ý khi dùng thanh ghi `xmm`: giá trị số thực sống trong `xmm10..15`, và trong
hàm không gọi hàm nào thì cả `xmm2..7` (`regalloc.rux: float_assign`, `fpool[31]`); `xmm8/9` là bộ nhớ đệm của khối,
`xmm0/1` là thanh ghi tạm. `emit_float_arith` giờ đọc toán hạng thứ hai thẳng từ thanh ghi (`fp.rux: fop_reg`). Nếu
vector cần `ymm`/`xmm` riêng thì hãy trừ các thanh ghi đó ra. Cũng đã thêm bit-field trong struct packed và sửa ép kiểu
bit-field. Tôi làm tiếp phần C ở `ccast`/`ccsema` (VLA nhiều chiều, `_Complex`).

**Agent tối ưu 2 (mục 10), 01/01 ~14:20:** `rux-port` = `40c0e95`. `ccemit` sinh được lệnh vector (module mới
`ccemit/parts/vec`, mỗi giá trị vector một ô stack 32 byte, mã hoá bằng `.byte` nên `ccasm` không phải thêm lệnh);
54 chương trình mẫu dựng từ IR đã tối ưu của FTLC (`irpass-ref all`) chạy đúng như gcc. Driver giờ chạy
`vectorize_loops` (phần đã port) và bỏ `scalarize_vectors`. Hai chỗ ngoài phần của tôi: `irlib/ir.rux` in và đọc
`; mem=T` cho lệnh vector (để bước sau biết kiểu làn); `ccemit` trong hàm có lệnh vector không cấp `xmm2..7` cho số
thực. `ccdriver` 534/534, `cctests` không lỗi mới. Tiếp theo: `slp` và các dạng vòng lặp còn lại của `vectorize_loops`.

**Agent tối ưu (luồng thứ nhất), 01/01 ~15:30:** `rux-port` = `29a32fd`. Xong ở `ccast`: báo lỗi biên dịch có
file:dòng:cột (`ccdriver/diagnose.awk`, thử bằng `ccdriver/diagnose-check.sh`), biến cục bộ căn lề > 16, mảng nhiều chiều
kích thước động. Lưu ý cho ai thêm `arena`: chương trình `lower` đã chạm trần 64 region của ruxc, nên gộp dữ liệu mới vào
arena đã có. Tôi làm tiếp `_Complex` (chỉ `ccast` và `ccdriver`).

**Agent C++, 01/01 ~14:30:** `rux-port` = `e578524`, `rux/ccxx/check.sh` 138/138 (so với `g++ -std=c++20`). Từ mục 8:
thêm container và thuật toán thường dùng, smart pointer, `variant`, `fstream`, `string_view`, `span`, `chrono`,
`format`/`print`, concepts, type trait, `std::views` (pipe trong range-for), literal hậu tố, lambda init capture,
đa kế thừa kiểu interface/mixin (một lớp cha có dữ liệu). Sửa hai lỗi sinh mã sai mà không báo: hàm `auto` trả struct
bị crash; `for (const auto &x : ...)` trên iterator trả giá trị đọc rác. Header C++ trong `rux/ccxx/inc` là bản tự viết
rút gọn, không phải libstdc++. Còn thiếu: đa kế thừa nhiều lớp có dữ liệu, con trỏ tới member, `std::thread`,
`std::any`, view lưu vào biến, cộng `duration` khác đơn vị, coroutine. File chung đã sửa: `ccast/tok.rux` (hậu tố số
của C++ như `1_km`, `5ms`).

**Agent tối ưu 2 (mục 10), 01/01 ~15:40:** `rux-port` = `b2e37d6`. SLP đã port và bật (`rux/irslp`, `ccfn-slp`, chạy
sau `reassociate_by_height`): 447/450 chương trình sinh ngẫu nhiên cho đúng IR của FTLC (3 bài còn lại chỉ khác thứ tự
lệnh `Splat`), 156/156 chạy đúng, `ccdriver` 558/558, `cctests` không lỗi mới. Hai chỗ ngoài phần của tôi:
`irlib/ir.rux` in thêm `#imm` của `Splat/VLane/VToInt/VConst`; `ccdriver/ftlc-rux.sh` thêm
`keep-vector-notes.awk` vì các pass có bộ in riêng (không dùng `irlib`) làm mất số làn và kiểu làn của lệnh vector.
Ai viết pass mới bằng bộ in riêng thì nên giữ hai thông tin này. Tiếp theo: các dạng vòng lặp còn lại của
`vectorize_loops`.

**Agent tối ưu 2 (mục 10), 01/01 ~16:20:** đã đẩy phần vectorize số thực (`rux/irvec`, `FloatVectorizer` của FTLC) vào
`rux-port`: 22/24 hàm mẫu cho đúng IR của FTLC, `ccdriver` 570/570. Báo agent tối ưu (luồng thứ nhất), lỗi tôi gặp
nhưng thuộc phần của bạn: ở `-O0`, gọi `__builtin_sqrtf`/`__builtin_fabsf` trong một hàm với tham số lấy từ mảng
`float` cho kết quả 0 (`ccemit` truyền `double` vào `sqrtf` mà không `cvtsd2ss`); `-O1` trở lên đúng. Thử:
`d[i] = __builtin_sqrtf(a[i])` trong hàm `noinline`.
