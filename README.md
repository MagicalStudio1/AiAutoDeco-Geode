# AiAutoDeco

Mod Geode cho Geometry Dash (Windows): thêm vài điểm trang trí nhỏ quanh các object đang chọn trong editor, có bước xem trước khi áp dụng.

Mod dùng quy tắc cố định để đặt object, không gọi mô hình AI nào.

## Cách dùng

1. Mở level trong editor và chọn một hoặc nhiều object.
2. Bấm `STYLE: ...` để đổi qua 20 bảng màu.
3. Bấm `AUTO DECO`, xem thông báo, rồi bấm `Apply`.

Mỗi lần dùng tối đa 6 object làm mốc và thêm tối đa 24 object.

## Tải bản build

Vào tab **Actions**, mở lần chạy thành công mới nhất và tải file trong mục **Artifacts**. Chép file `.geode` vào thư mục `geode/mods` của game.

## Tự build

Cần Geode SDK v6.1.0 trở lên và biến môi trường `GEODE_SDK`.

```sh
geode build
```
