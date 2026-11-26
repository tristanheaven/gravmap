#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <inttypes.h>
#include <math.h>
#include <png.h>
#include <time.h>

#include "astro_math.h"
#include "core_math.h"

#define IMG_W 256
#define IMG_H 256

static double unixtojd(const time_t t)
{
	return (t / 86400.0 ) + 2440587.5;
}

static void write_png(FILE *file, uint8_t z, uint8_t x, uint8_t y, time_t t)
{
	png_image img;
	memset(&img, '\0', sizeof(img));

	img.version = PNG_IMAGE_VERSION;
	img.width = IMG_W;
	img.height = IMG_H;
	img.format = PNG_FORMAT_RGB;
	img.flags = PNG_IMAGE_FLAG_FAST;
	img.opaque = NULL;
	img.colormap_entries = 256;

	struct rgb (*img_data)[IMG_H] = malloc(sizeof(*img_data) * IMG_W);
	if (!img_data)
		return;

	memset(img_data, '\0', sizeof(*img_data) * IMG_W);

	colour(img_data, x, y, z, unixtojd(t), t % DAY_IN_SECONDS);

	png_image_write_to_stdio(&img, file, 0, img_data, 0, NULL);

	free(img_data);
	png_image_free(&img);
}

#ifndef __EMSCRIPTEN__
int main(int argc, char *argv[])
{
	if (argc != 5) {
		puts("usage: gravmap z x y t");
		puts("z: map zoom level");
		puts("x: x tile position");
		puts("y: y tile position");
		puts("t: time in seconds from 1970");

		return EXIT_FAILURE;
	}

	const uint8_t z = atoi(argv[1]);
	const uint8_t x = atoi(argv[2]);
	const uint8_t y = atoi(argv[3]);
	const time_t t = strtoimax(argv[4], NULL, 10);

	write_png(stdout, z, x, y, t);

	return EXIT_SUCCESS;
}
#endif

struct tile_s {
	uint32_t size;
	uint8_t data[];
};

struct tile_s *pngtile(uint8_t z, uint8_t x, uint8_t y, time_t t)
{
	char *buf = NULL;
	size_t size = 0;
	FILE *file = open_memstream(&buf, &size);
	if (!file)
		return NULL;

	write_png(file, z, x, y, t);
	fclose(file);

	struct tile_s *tile = malloc(sizeof(struct tile_s) + size);
	if (!tile) {
		free(buf);
		return NULL;
	}

	tile->size = size;
	memcpy(tile->data, buf, size);
	free(buf);

	return tile;
}

void tilefree(struct tile_s *tile)
{
	free(tile);
}
