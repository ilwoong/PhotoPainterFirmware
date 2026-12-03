# PhotoPainter

## Waveshare Electronics
waveshare electronics</br>
![waveshare_logo.png](waveshare_logo.png)

---

## 한국어 설명

이 예제 코드는 PhotoPainter용 예제 코드로, 오픈 소스로 공개합니다. 버그를 발견하면 언제든지 알려주세요.

관련 자료 주소:  
[PhotoPainter - Waveshare Wiki](https://www.waveshare.com/wiki/PhotoPainter)  

## 이미지 제작
1. Photoshop으로 디더링 이미지를 만든 다음 SD 카드로 옮깁니다. 참고 튜토리얼:  
[E-Paper-Floyd-Steinberg - Waveshare Wiki](https://www.waveshare.com/wiki/E-Paper_Floyd-Steinberg)  

2. Dr. Fedor G. Sarafanov가 공유해 준 이미지 제작 도구를 사용합니다:  
[Image Tool by Dr. Fedor G. Sarafanov](http://fedorsarafanov.github.io/imagetool/) 

3. Waveshare에서 제공하는 7색 디더링 이미지 변환 도구를 사용합니다. 다운로드 링크:  
[ConverTo7c_bmp.zip](https://files.waveshare.com/upload/e/ea/ConverTo7c_bmp.zip)  

### 이미지 변환 도구 사용법

#### Windows

- **이미지 한 장 변환**  
  `이미지`를 `convert.exe` 위로 끌어다 놓으면 변환이 완료됩니다.

- **이미지 일괄 변환**  
  `이미지`, `convert.exe`, `converterTo7color_all.cmd`를 같은 폴더에 넣은 다음 `converterTo7color_all.cmd` 파일을 더블 클릭하면 일괄 변환됩니다.

#### MAC

`이미지`, `convert`, `converterTo7color_all`을 같은 폴더에 넣습니다.

터미널을 열고 해당 폴더로 이동합니다.
> cd xxxx/xxx/xxx/

- **이미지 한 장 변환**  
  다음 명령으로 `convert`에 실행 권한을 부여합니다.
  >sudo chmod +x convert
  
  이미지를 변환합니다.
  >./convert 이미지_이름

- **이미지 일괄 변환**  
  먼저 `convert` 파일에 실행 권한을 부여해야 합니다.
  
  다음 명령으로 `converterTo7color_all.sh`에 실행 권한을 부여합니다.
  >sudo chmod +x converterTo7color_all.sh

  이미지를 변환합니다.
  >./converterTo7color_all.sh

## 이 저장소에서 바뀐 점

이 저장소는 [waveshareteam/PhotoPainter](https://github.com/waveshareteam/PhotoPainter)의 펌웨어를 수정한 버전입니다.

- **설정 파일:** 자동 전환 간격과 모드를 펌웨어를 다시 빌드하지 않고 SD 카드의 `config.txt`로 정합니다.
- **검은 화면 수정:** 변환 도구를 거치지 않은 BMP도 가장 가까운 색으로 매핑하고 디더링해서 표시합니다. 원본 펌웨어에서는 이런 사진이 검은 화면으로 나왔습니다.
- **지원 형식 확대:** 24비트와 32비트 BMP, top-down BMP를 읽습니다.
- **파일 필터:** `pic` 폴더에서 `.bmp` 파일만 사용합니다. Mac의 `._` 파일, 숨김 파일, 폴더, 다른 확장자 파일은 건너뜁니다.
- **오류 표시:** 사진을 읽지 못하면 멈추지 않고 화면에 원인을 표시하며, SD 카드의 `status.txt`에 기록을 남깁니다.

> 참고: 이 수정 사항은 PC에서 펌웨어 코드를 실행해 검증했으며, 실제 기기에서는 아직 테스트하지 않았습니다.

검증 결과와 원인 분석 같은 세부 내용은 [docs/firmware-notes.md](docs/firmware-notes.md)에 있습니다.

## SD 카드 준비

1. SD 카드를 FAT32로 포맷합니다.
2. 카드 루트에 `pic` 폴더를 만들고 BMP 파일을 복사합니다.
3. 필요하면 카드 루트에 `config.txt`를 만듭니다. 없으면 처음 부팅할 때 기본 설정 파일이 자동으로 만들어집니다.

사진은 800×480 또는 480×800 크기의 24비트 BMP를 권장합니다. 압축된 BMP와 8비트 BMP는 지원하지 않습니다. 파일 이름은 92바이트(한글 약 30자) 이하여야 합니다.

## 설정 파일 (config.txt)

```
# PhotoPainter settings
interval = 12h
mode = 0
```

| 키 | 값 | 기본값 |
|---|---|---|
| `interval` | AUTO-NEXT가 ON일 때의 자동 전환 간격. `15m`, `30m`, `2h`, `1h30m`, `1d`처럼 적고, 숫자만 적으면 분 단위입니다. 범위는 1분~30일입니다. | `12h` |
| `mode` | `0`: `pic` 폴더를 읽어 이름순으로 정렬<br>`1`: `pic` 폴더를 읽되 정렬하지 않음<br>`2`: 직접 작성한 `fileList.txt` 사용 | `0` |

- `#` 뒤는 주석입니다.
- 값이 없거나 잘못된 항목은 기본값으로 동작하고, 그 내용이 `status.txt`에 기록됩니다.
- 파일은 UTF-8 또는 ASCII로 저장해야 합니다. UTF-16(메모장의 "유니코드")은 읽지 못합니다.

## 문제 해결

사진이 표시되지 않으면 화면에 나온 오류 문구와 SD 카드 루트의 `status.txt`를 확인하세요. `status.txt`에는 적용된 설정, 건너뛴 파일, 표시한 사진, 실패 원인이 부팅할 때마다 새로 기록됩니다. 오류 화면에서 NEXT 버튼을 누르면 다음 사진으로 넘어갑니다.

## 빌드

Pico SDK(1.5.1에서 확인)와 `arm-none-eabi-gcc`, CMake가 필요합니다.

```sh
mkdir build && cd build
PICO_SDK_PATH=/path/to/pico-sdk cmake .. && make
```

미리 빌드된 펌웨어는 [Releases](https://github.com/ilwoong/PhotoPainterFirmware/releases)에서 받을 수 있습니다.

직접 빌드한 결과물은 `build/epd.uf2`입니다. RUN 버튼을 누른 채 BOOT 버튼을 누르고, RUN을 먼저 뗀 다음 BOOT를 떼면 USB 드라이브가 나타납니다. 여기에 `.uf2` 파일을 복사하면 펌웨어가 올라갑니다.

---

## English

This example code is for PhotoPainter, which is open-sourced in a friendly manner. If you find any bugs, please feel free to report them.

Related documentation can be found at:  
[PhotoPainter - Waveshare Wiki](https://www.waveshare.com/wiki/PhotoPainter)  

## Image Preparation
1.Using Photoshop to create a dithered image and then importing it to an SD card. For a tutorial, please refer to:  
[E-Paper-Floyd-Steinberg - Waveshare Wiki](https://www.waveshare.com/wiki/E-Paper_Floyd-Steinberg)  

2.Use the image-making tool - courtesy of Dr. Fedor G. Sarafanov:  
[Image Tool by Dr. Fedor G. Sarafanov](http://fedorsarafanov.github.io/imagetool/) 

3.Using our provided 7-color dithering image conversion tool. Download link:  
[ConverTo7c_bmp.zip](https://files.waveshare.com/upload/e/ea/ConverTo7c_bmp.zip)  

### How to Use the Image Conversion Tool

#### For Windows:

- **Single Image Conversion**  
  Drag the image onto `convert.exe` to complete the conversion.

- **Batch Image Conversion**   
  Place the `images`, `convert.exe`, and `converterTo7color_all.cmd` in the same folder. Double-click the `converterTo7color_all.cmd` file to perform batch conversion.

#### For MAC:

Place the `images`, `convert` and `converterTo7color_all` in the same folder.

Open the terminal and navigate to the corresponding folder:
> cd xxxx/xxx/xxx/

- **Single Image Conversion**  
  Grant execution permission to `convert`:
  >sudo chmod +x convert
  
  Convert the image:
  >./convert image_name

- **Batch Image Conversion**  
  You need to first grant execution permissions to the `convert` file.

  Grant execution permission to `converterTo7color_all.sh`:
  >sudo chmod +x converterTo7color_all.sh

  Convert the images:
  >./converterTo7color_all.sh

## Changes in This Fork

This repository is a modified version of the [waveshareteam/PhotoPainter](https://github.com/waveshareteam/PhotoPainter) firmware.

- **Settings file:** The auto-change interval and the mode are set in `config.txt` on the SD card, without rebuilding the firmware.
- **Black screen fix:** BMP files that did not go through the conversion tool are mapped to the nearest colour and dithered. The original firmware showed such pictures as a black screen.
- **More formats:** 24-bit and 32-bit BMP files and top-down BMP files are read.
- **File filter:** Only `.bmp` files in the `pic` folder are used. Mac `._` files, hidden files, folders and files with other extensions are skipped.
- **Error reporting:** If a picture cannot be read, the firmware does not hang. It shows the reason on the screen and writes a log to `status.txt` on the SD card.

> Note: These changes were verified by running the firmware code on a PC. They have not yet been tested on a real device.

Details such as verification results and root-cause analysis are in [docs/firmware-notes.md](docs/firmware-notes.md) (Korean).

## SD Card Preparation

1. Format the SD card as FAT32.
2. Create a `pic` folder in the root of the card and copy the BMP files into it.
3. Optionally create `config.txt` in the root of the card. If it is missing, a default one is written on the first boot.

24-bit BMP files of 800×480 or 480×800 are recommended. Compressed BMP and 8-bit BMP files are not supported. A file name must be 92 bytes or shorter.

## Settings File (config.txt)

```
# PhotoPainter settings
interval = 12h
mode = 0
```

| Key | Value | Default |
|---|---|---|
| `interval` | Auto-change interval when AUTO-NEXT is ON. Write it like `15m`, `30m`, `2h`, `1h30m` or `1d`; a bare number means minutes. The range is 1 minute to 30 days. | `12h` |
| `mode` | `0`: scan the `pic` folder and sort by name<br>`1`: scan the `pic` folder without sorting<br>`2`: use a `fileList.txt` you wrote yourself | `0` |

- Text after `#` is a comment.
- A missing or invalid value falls back to the default, and this is recorded in `status.txt`.
- Save the file as UTF-8 or ASCII. UTF-16 (Notepad's "Unicode") cannot be read.

## Troubleshooting

If a picture is not shown, check the error text on the screen and `status.txt` in the root of the SD card. `status.txt` is rewritten on every boot with the applied settings, skipped files, the picture shown and the reason for any failure. On the error screen, press the NEXT button to move to the next picture.

## Build

You need the Pico SDK (checked with 1.5.1), `arm-none-eabi-gcc` and CMake.

```sh
mkdir build && cd build
PICO_SDK_PATH=/path/to/pico-sdk cmake .. && make
```

Prebuilt firmware is available from [Releases](https://github.com/ilwoong/PhotoPainterFirmware/releases).

The output of your own build is `build/epd.uf2`. Hold RUN, press BOOT, release RUN first and then BOOT, and a USB drive appears. Copy the `.uf2` file to it to flash the firmware.

---
