# Converting Pictures to 7 Colours

[한국어](image-preparation.md)

This firmware maps unconverted BMP files to the nearest colour, so conversion is optional. Converting on a PC beforehand lets you check and adjust the result. For picture size and format requirements, see [README.en.md](../README.en.md#sd-card-preparation).

## Ways to Convert

1. **Photoshop:** Create a dithered image and copy it to the SD card. The tutorial is at [E-Paper-Floyd-Steinberg - Waveshare Wiki](https://www.waveshare.com/wiki/E-Paper_Floyd-Steinberg).
2. **Web tool:** Use the [Image Tool](http://fedorsarafanov.github.io/imagetool/) shared by Dr. Fedor G. Sarafanov.
3. **Waveshare conversion tool:** Use Waveshare's 7-colour dithering conversion tool, [ConverTo7c_bmp.zip](https://files.waveshare.com/upload/e/ea/ConverTo7c_bmp.zip). Its usage is described below.

## Using the Waveshare Conversion Tool

### Windows

- **Single image:** Drag the image onto `convert.exe`.
- **Batch conversion:** Put the images, `convert.exe` and `converterTo7color_all.cmd` in the same folder, then double-click `converterTo7color_all.cmd`.

### Mac

Put the images, `convert` and `converterTo7color_all.sh` in the same folder, then go to that folder in the terminal.

```sh
cd xxxx/xxx/xxx/
```

- **Single image:** Give `convert` execute permission, then convert.

  ```sh
  sudo chmod +x convert
  ./convert image_name
  ```

- **Batch conversion:** With `convert` already executable, give `converterTo7color_all.sh` execute permission and run it.

  ```sh
  sudo chmod +x converterTo7color_all.sh
  ./converterTo7color_all.sh
  ```
