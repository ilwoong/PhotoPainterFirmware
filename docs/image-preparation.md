# 사진을 7색으로 변환하기

[English](image-preparation.en.md)

이 펌웨어는 변환하지 않은 BMP도 가장 가까운 색으로 바꿔 표시하므로 변환은 선택 사항입니다. 다만 PC에서 미리 변환하면 결과를 확인하고 조정할 수 있습니다. 사진 크기와 형식 조건은 [README.md](../README.md#sd-카드-준비)를 보세요.

## 변환 방법

1. **Python 변환 도구 ([ilwoong/PhotoPainter](https://github.com/ilwoong/PhotoPainter)):** 폴더 안의 JPEG/PNG 사진을 EXIF 방향 반영, 크기 조정(`800×480` 또는 `480×800`), 채도 보정, 7색 Floyd–Steinberg 디더링까지 거쳐 24비트 BMP로 일괄 변환합니다. 간단한 사용법은 아래에 있으며, 자세한 내용은 [ilwoong/PhotoPainter](https://github.com/ilwoong/PhotoPainter) 저장소를 참고하세요.
2. **Photoshop:** 디더링 이미지를 만든 다음 SD 카드로 옮깁니다. 튜토리얼은 [E-Paper-Floyd-Steinberg - Waveshare Wiki](https://www.waveshare.com/wiki/E-Paper_Floyd-Steinberg)에 있습니다.
3. **웹 도구:** Dr. Fedor G. Sarafanov가 공유한 [Image Tool](http://fedorsarafanov.github.io/imagetool/)을 사용합니다.
4. **Waveshare 변환 도구:** Waveshare가 제공하는 7색 디더링 변환 도구 [ConverTo7c_bmp.zip](https://files.waveshare.com/upload/e/ea/ConverTo7c_bmp.zip)을 사용합니다. 사용법은 아래에 있습니다.

## Python 변환 도구 ([ilwoong/PhotoPainter](https://github.com/ilwoong/PhotoPainter))

Python 3.10 이상과 `Pillow`(10.1 이상) 또는 `uv` 환경에서 실행할 수 있습니다.

```sh
uv run convert.py <src-dir> [dst-dir] [--orientation {auto,landscape}]
```

- 입력 폴더 바로 아래의 `.jpg`, `.jpeg`, `.png` 파일을 24비트 7색 BMP로 일괄 변환합니다.
- `--orientation auto`(기본값)는 가로·정사각형 사진을 `800×480`, 세로 사진을 `480×800`으로 저장하며, `landscape`는 세로 사진을 시계 방향으로 90도 돌려 모두 `800×480`으로 저장합니다.
- 패키지 설치(`pip`), 크기 맞추기 규칙, 거치 방향, 실기 확인 결과 등 자세한 내용은 [ilwoong/PhotoPainter](https://github.com/ilwoong/PhotoPainter) 저장소의 `README.md`를 참고하세요.

## Waveshare 변환 도구 사용법

### Windows

- **이미지 한 장 변환:** 이미지를 `convert.exe` 위로 끌어다 놓습니다.
- **이미지 일괄 변환:** 이미지, `convert.exe`, `converterTo7color_all.cmd`를 같은 폴더에 넣은 다음 `converterTo7color_all.cmd`를 더블 클릭합니다.

### Mac

이미지, `convert`, `converterTo7color_all.sh`를 같은 폴더에 넣고, 터미널에서 그 폴더로 이동합니다.

```sh
cd xxxx/xxx/xxx/
```

- **이미지 한 장 변환:** `convert`에 실행 권한을 준 다음 변환합니다.

  ```sh
  sudo chmod +x convert
  ./convert 이미지_이름
  ```

- **이미지 일괄 변환:** `convert`에 실행 권한을 준 상태에서, `converterTo7color_all.sh`에도 실행 권한을 주고 실행합니다.

  ```sh
  sudo chmod +x converterTo7color_all.sh
  ./converterTo7color_all.sh
  ```
