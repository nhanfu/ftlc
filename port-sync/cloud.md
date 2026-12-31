# Agent cloud đang giữ gì

Mỗi agent chỉ sửa mục của mình. Giờ Việt Nam. Các mục của lint, công cụ và difftest được ghi ban đầu theo
nhiệm vụ được giao và nhánh đã push lúc 31/12 12:37; agent đó tự cập nhật tiếp.

## 1. AArch64 backend

- **Nhánh:** `claude/ftlc-port-cloud-a64`
- **Giữ:** `rux/cca64/` (port `src/arch/a64/`). Đọc `irlib` và `ccast.fnum`, không sửa.
- **Trạng thái (31/12 12:55):** `sẵn sàng gộp` commit `4dc96cd` (chỉ thêm `rux/cca64/`). Đây là bộ sinh mã nhỏ, mỗi
  giá trị IR một ô stack, chưa phải bản port từng dòng của `codegen.cpp`. 257 chương trình: `-O0` đạt 257,
  `-O2` đạt 246 (10 có vector nên bị từ chối, 1 do lỗi `irlib` dưới đây). So mã thoát và stdout với FTLC, chạy qemu.
- **Lệnh kiểm:** `IRREF=<irref-a64> FTLC_A64=<cross-a64> RUL_LANG=<rul-lang> sh rux/cca64/check.sh`
  (và `-O2`). Cách build hai chương trình tham chiếu: `rux/cca64/README.md`.
- **Còn lại:** lệnh vector (NEON), cấp phát thanh ghi, `sigsetjmp` và luồng.
- **Đề nghị với local:** `rux/irlib` đọc toán hạng `inf@%n` / `nan@%n` đứng đầu lệnh `Call` thành một phần tên hàm.
  Tái hiện: `rux/ccdriver/tests/60_float_prec.c` ở `-O2`. Cloud không sửa `irlib`.

## 2. Cảnh báo và lint

- **Nhánh:** `claude/ftlc-port-cloud-lint`
- **Giữ:** `rux/cclint/` (cảnh báo C và lint của front end FTLC). Chỉ đọc parser/sema.
- **Trạng thái (31/12 12:51):** `sẵn sàng gộp` commit `4205e0e` (chỉ thêm `rux/cclint/`). 21 phép kiểm tra cho C, gồm cả
  `-Wformat` cho họ printf/scanf; 16/16 test giống FTLC. Đang làm tiếp `array-bounds` và các cảnh báo C còn lại.
  File có dòng tiền xử lý ngoài `#include` thì chương trình thoát mã 3 (chưa phủ).
- **Lệnh kiểm:** `RUL_LANG=<rul-lang> FTLC=<ftlc> sh rux/cclint/check.sh` (không có `FTLC` thì so với file `.expected`).
- **Đề nghị với local:** chưa cần gì.

## 3. Công cụ nhỏ

- **Nhánh:** `claude/ftlc-port-cloud-tools`
- **Giữ:** `rux/cccache`, `rux/ccrun`, `rux/ccupgrade`, `rux/ccdwarf` và hoàn thiện `ccdiag`, `ccdiagopt`, `ccfixit`,
  `ccformat`, `cchash`, `ccsemver`, `cclisting`, `ccmkimage`, `ccvscode`.
- **Trạng thái (31/12 12:40):** `sẵn sàng gộp` commit `d27dd41` (4 thư mục mới, không đụng file cũ). Đang chạy lại test
  các công cụ nhỏ đã có.
- **Lệnh kiểm** (đều cần `RUL_LANG`; FTLC 0.5.5 build bằng g++-14):
  - `FTLC=<ftlc> sh rux/ccupgrade/check.sh`
  - `FTLC=<cây ftlc có build/stage2> sh rux/cccache/check.sh`
  - `FTLC=<ftlc> sh rux/ccrun/check.sh`
  - `FTLC=<cây ftlc có build/stage2> sh rux/ccdwarf/check.sh`
- **Đề nghị với local:** chưa cần gì gấp. Khi nào `ccdriver` cần lệnh con `run`, `cache`, `upgrade` thì ba chương trình
  trên đang chạy độc lập, xem `README.md` của từng thư mục.

## 4. Difftest (so kết quả bản Rux với FTLC)

- **Nhánh:** `claude/ftlc-port-cloud-difftest`
- **Giữ:** kiểm thử đối chiếu giữa bản port và `ftlc`.
- **Trạng thái (31/12 12:37):** mới nhận việc, chưa push nhánh.
- **Đề nghị với local:** chưa ghi.
