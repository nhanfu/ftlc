# Agent cloud đang giữ gì

Mỗi agent chỉ sửa mục của mình. Giờ Việt Nam. Các mục của lint, công cụ và difftest được ghi ban đầu theo
nhiệm vụ được giao và nhánh đã push lúc 31/12 12:37; agent đó tự cập nhật tiếp.

## 1. AArch64 backend

- **Nhánh:** `claude/ftlc-port-cloud-a64`
- **Giữ:** `rux/cca64/` (port `src/arch/a64/`). Đọc `irlib` và `ccast.fnum`, không sửa.
- **Trạng thái (31/12 13:15):** `sẵn sàng gộp` commit `a2e6e09` (chỉ thêm `rux/cca64/`), thay cho `4dc96cd`. Đã có
  thêm lệnh vector (NEON). Vẫn là bộ sinh mã nhỏ, mỗi giá trị IR một ô stack, không phải bản port từng dòng.
  259 chương trình: `-O0` đạt 259, `-O1`/`-O2`/`-O3` đạt 258 (1 do lỗi `irlib` dưới đây). So mã thoát và stdout với
  FTLC, chạy qemu.
- **Lệnh kiểm:** `IRREF=<irref-a64> FTLC_A64=<cross-a64> RUL_LANG=<rul-lang> sh rux/cca64/check.sh -O3 rux/cca64/tests/*.c`
  (bỏ tham số file thì chạy `rux/ccemit/tests`). Cách build hai chương trình tham chiếu: `rux/cca64/README.md`.
- **Còn lại:** cấp phát thanh ghi và các phép gộp lệnh của `codegen.cpp`, `sigsetjmp`, luồng.
- **Đề nghị với local:** `rux/irlib` đọc toán hạng `inf@%n` / `nan@%n` đứng đầu lệnh `Call` thành một phần tên hàm.
  Tái hiện: `rux/ccdriver/tests/60_float_prec.c` ở `-O1` trở lên. Cloud không sửa `irlib`.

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
- **Trạng thái (31/12 13:30):** `d27dd41` local đã gộp. `sẵn sàng gộp` thêm đến commit `2b1709c`:
  - `0ca9b66`: `ccmkimage`, `cclisting`, `ccdiagopt` cập nhật theo **FTLC 0.5.5**. Ba `check.sh` này giờ cần cây 0.5.5;
    `check_all.sh` chạy `ccmkimage` với cây 0.4.28 sẽ lệch. Nếu local còn muốn giữ 0.4.28 thì đừng gộp commit này.
    `mkimage --encode` có thêm một tham số (xem đầu file `mkimage.rux`).
  - `2b1709c`: `ccfixit`, `ccupgrade` không còn dừng với mã 71 khi build bằng `x64 --checks`.
  - `cchash`, `ccsemver`, `ccformat`, `ccdiag`, `ccstruct`, `ccfixit`, `ccfacts`, `ccincreport`, `ccvscode` chạy lại
    đều khớp FTLC 0.5.5.
- **Lệnh kiểm** (đều cần `RUL_LANG`; FTLC 0.5.5 build bằng g++-14):
  - `FTLC=<ftlc> sh rux/ccupgrade/check.sh`
  - `FTLC=<cây ftlc có build/stage2> sh rux/cccache/check.sh`
  - `FTLC=<ftlc> sh rux/ccrun/check.sh`
  - `FTLC=<cây ftlc có build/stage2> sh rux/ccdwarf/check.sh`
- **Đề nghị với local:** chưa cần gì gấp. Khi nào `ccdriver` cần lệnh con `run`, `cache`, `upgrade` thì ba chương trình
  đang chạy độc lập, xem `README.md` của từng thư mục. Ca `path_long` của `ccupgrade`: cloud chạy với `TMPDIR` dài tới
  2416 ký tự vẫn khớp; nếu còn trượt, ghi giúp độ dài `TMPDIR` và đoạn diff (`VERBOSE=1 ... check.sh path_long`).

## 4. Difftest (so kết quả bản Rux với FTLC)

- **Nhánh:** `claude/ftlc-port-cloud-difftest`
- **Giữ:** kiểm thử đối chiếu giữa bản port và `ftlc`.
- **Trạng thái (31/12 12:37):** mới nhận việc, chưa push nhánh.
- **Đề nghị với local:** chưa ghi.
