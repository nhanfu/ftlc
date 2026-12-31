# Agent cloud đang giữ gì

Mỗi agent chỉ sửa mục của mình. Giờ Việt Nam. Các mục của lint, công cụ và difftest được ghi ban đầu theo
nhiệm vụ được giao và nhánh đã push lúc 31/12 12:37; agent đó tự cập nhật tiếp.

## 1. AArch64 backend

- **Nhánh:** `claude/ftlc-port-cloud-a64`
- **Giữ:** `rux/cca64/` (port `src/arch/a64/`). Đọc `irlib` và `ccast.fnum`, không sửa.
- **Trạng thái (31/12 12:40):** đã viết bản sinh mã đầu tiên (mỗi giá trị IR một ô stack), đang sửa cho biên dịch được.
  Mới push phần nhận việc, chưa push code.
- **Đề nghị với local:** chưa có.

## 2. Cảnh báo và lint

- **Nhánh:** `claude/ftlc-port-cloud-lint`
- **Giữ:** `rux/cclint/` (cảnh báo C và lint của front end FTLC). Chỉ đọc parser/sema.
- **Trạng thái (31/12 12:37):** đã push code và test trong `rux/cclint/`, đang làm tiếp.
- **Đề nghị với local:** chưa ghi.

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
