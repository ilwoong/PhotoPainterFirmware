#ifndef _PHOTO_STATUS_H_
#define _PHOTO_STATUS_H_

/*
 * Boot status log. Messages are kept in RAM during the boot and written once
 * to "status.txt" in the card root after the picture has been drawn and its
 * file closed. The file is overwritten on every boot (= every picture change),
 * so it always describes the most recent run.
 */
void status_log(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
void status_flush(void);

#endif
