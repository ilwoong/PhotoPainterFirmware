# Converting Pictures to 7 Colours

[한국어](image-preparation.md)

This firmware maps unconverted BMP files to the nearest colour, so conversion is optional. Converting on a PC beforehand lets you check and adjust the result. For picture size and format requirements, see [README.en.md](../README.en.md#sd-card-preparation).

## Ways to Convert

1. **Python conversion tool ([ilwoong/PhotoPainter](https://github.com/ilwoong/PhotoPainter)):** Batch-converts JPEG/PNG pictures in a folder into 24-bit 7-colour BMP files with EXIF orientation handling, resizing (`800×480` or `480×800`), saturation adjustment and Floyd–Steinberg dithering. A short summary is below; see the [ilwoong/PhotoPainter](https://github.com/ilwoong/PhotoPainter) repository for full details.
2. **Photoshop:** Create a dithered image and copy it to the SD card. The tutorial is at [E-Paper-Floyd-Steinberg - Waveshare Wiki](https://www.waveshare.com/wiki/E-Paper_Floyd-Steinberg).
3. **Web tool:** Use the [Image Tool](http://fedorsarafanov.github.io/imagetool/) shared by Dr. Fedor G. Sarafanov.
4. **Waveshare conversion tool:** Use Waveshare's 7-colour dithering conversion tool, [ConverTo7c_bmp.zip](https://files.waveshare.com/upload/e/ea/ConverTo7c_bmp.zip). Its usage is described below.

## Python Conversion Tool ([ilwoong/PhotoPainter](https://github.com/ilwoong/PhotoPainter))

Requires Python 3.10+ with `Pillow` (10.1+) or `uv`.

```sh
uv run convert.py <src-dir> [dst-dir] [--orientation {auto,landscape}]
```

- Batch-converts `.jpg`, `.jpeg` and `.png` files directly inside `<src-dir>` into 24-bit 7-colour BMP files.
- `--orientation auto` (default) saves landscape and square photos as `800×480` and portrait photos as `480×800`; `landscape` rotates portrait photos 90° clockwise so all outputs are `800×480`.
- For installation (`pip`), resizing rules, frame orientation and device test notes, see the `README.md` in [ilwoong/PhotoPainter](https://github.com/ilwoong/PhotoPainter) (Korean).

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
