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

---