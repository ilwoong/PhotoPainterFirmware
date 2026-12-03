# PhotoPainter 펌웨어

[English](README.en.md)

Waveshare PhotoPainter(RP2040, 7.3인치 7색 e-Paper 액자)용 펌웨어입니다. [waveshareteam/PhotoPainter](https://github.com/waveshareteam/PhotoPainter)를 수정한 버전이며, 기기 자체에 대한 설명은 [Waveshare 위키](https://www.waveshare.com/wiki/PhotoPainter)에 있습니다.

## 원본 펌웨어와 달라진 점

- **설정 파일:** 자동 전환 간격과 모드를 SD 카드의 `config.txt`로 정합니다. 펌웨어를 다시 빌드할 필요가 없습니다.
- **색 처리:** 7색으로 변환하지 않은 BMP도 가장 가까운 색으로 바꿔 표시합니다. 원본 펌웨어에서는 이런 사진이 검게 나올 수 있었습니다.
- **지원 형식:** 압축하지 않은 24비트와 32비트 BMP, top-down BMP를 읽습니다.
- **파일 필터:** `pic` 폴더를 읽을 때 `.bmp` 파일만 사용합니다. Mac의 `._` 파일, 숨김 파일, 폴더는 건너뜁니다.
- **오류 표시:** 사진을 읽지 못하면 화면에 원인을 표시하고 SD 카드의 `status.txt`에 기록합니다.

> 참고: 이 수정 사항은 PC에서 펌웨어 코드를 실행해 검증했으며, 실제 기기에서는 아직 테스트하지 않았습니다. 검증 결과와 원인 분석은 [docs/firmware-notes.md](docs/firmware-notes.md)에 있습니다.

## 펌웨어 설치

1. [Releases](https://github.com/ilwoong/PhotoPainterFirmware/releases)에서 `photopainter_config.uf2`를 받습니다.
2. 기기를 USB로 PC에 연결합니다.
3. RUN 버튼을 누른 채 BOOT 버튼을 누르고, RUN을 먼저 뗀 다음 BOOT를 뗍니다. PC에 USB 드라이브가 나타납니다.
4. 그 드라이브에 `.uf2` 파일을 복사합니다.

## SD 카드 준비

1. SD 카드를 FAT32로 포맷합니다.
2. 카드 루트에 `pic` 폴더를 만들고 BMP 파일을 복사합니다.
3. 필요하면 카드 루트에 `config.txt`를 만듭니다. 없으면 처음 부팅할 때 기본 설정 파일이 자동으로 만들어집니다.

사진 조건은 다음과 같습니다.

- **크기:** 800×480 또는 480×800으로 맞춥니다. 펌웨어는 사진 크기를 조정하지 않습니다.
- **형식:** 압축하지 않은 24비트 또는 32비트 BMP만 읽습니다.
- **파일 이름:** 92바이트(한글 약 30자) 이하여야 합니다. 더 긴 파일은 건너뜁니다.

7색으로 미리 변환하는 것은 선택 사항입니다. JPEG/PNG 사진을 크기 조정과 7색 디더링까지 한꺼번에 변환하려면 [ilwoong/PhotoPainter](https://github.com/ilwoong/PhotoPainter)를 참고하세요. 그 밖의 변환 도구와 사용법은 [docs/image-preparation.md](docs/image-preparation.md)에 있습니다.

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
- 값이 없는 항목은 기본값으로 동작합니다. 값이 잘못된 항목도 기본값으로 동작하며, 이 경우 `status.txt`에 기록됩니다.
- 파일은 UTF-8 또는 ASCII로 저장해야 합니다. UTF-16(메모장의 "유니코드")은 읽지 못합니다.
- `mode = 2`일 때는 카드 루트의 `fileList.txt`에 사진 경로를 한 줄에 하나씩 `pic/photo.bmp`처럼 적습니다. 이 모드에서는 파일 필터가 적용되지 않습니다.

## 문제 해결

- **사진이 표시되지 않을 때:** 화면에 나온 오류 문구와 SD 카드 루트의 `status.txt`를 확인합니다. 오류 화면에서 NEXT 버튼을 누르면 다음 사진으로 넘어갑니다.
- **`status.txt`:** 적용된 설정, 건너뛴 파일, 표시한 사진, 실패 원인이 적힙니다. 화면을 갱신할 때마다 새로 쓰이며, 내용이 길면 뒷부분이 생략됩니다.
- **자동 전환이 안 될 때:** USB가 연결되어 있는 동안에는 자동 전환이 동작하지 않고 NEXT 버튼으로만 사진이 바뀝니다. 원본 펌웨어와 같은 동작입니다.

## 소스에서 빌드

Pico SDK(1.5.1에서 확인)와 `arm-none-eabi-gcc`, CMake가 필요합니다.

```sh
mkdir build && cd build
PICO_SDK_PATH=/path/to/pico-sdk cmake .. && make
```

결과물은 `build/epd.uf2`입니다. [펌웨어 설치](#펌웨어-설치)와 같은 방법으로 기기에 올립니다.
