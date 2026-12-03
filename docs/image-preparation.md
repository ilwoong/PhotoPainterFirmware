# 사진을 7색으로 변환하기

[English](image-preparation.en.md)

이 펌웨어는 변환하지 않은 BMP도 가장 가까운 색으로 바꿔 표시하므로 변환은 선택 사항입니다. 다만 PC에서 미리 변환하면 결과를 확인하고 조정할 수 있습니다. 사진 크기와 형식 조건은 [README.md](../README.md#sd-카드-준비)를 보세요.

## 변환 방법

1. **Photoshop:** 디더링 이미지를 만든 다음 SD 카드로 옮깁니다. 튜토리얼은 [E-Paper-Floyd-Steinberg - Waveshare Wiki](https://www.waveshare.com/wiki/E-Paper_Floyd-Steinberg)에 있습니다.
2. **웹 도구:** Dr. Fedor G. Sarafanov가 공유한 [Image Tool](http://fedorsarafanov.github.io/imagetool/)을 사용합니다.
3. **Waveshare 변환 도구:** Waveshare가 제공하는 7색 디더링 변환 도구 [ConverTo7c_bmp.zip](https://files.waveshare.com/upload/e/ea/ConverTo7c_bmp.zip)을 사용합니다. 사용법은 아래에 있습니다.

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
