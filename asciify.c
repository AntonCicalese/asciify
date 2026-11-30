#include <stdio.h>
#include <stdlib.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define TRUECOLOR_SEQ "[38;2;" /* [38;2;R;G;Bm */

#define IMG_SIZE 100
#define IMG_DEPTH 3

enum RecStd {
	REC_601,
	REC_709
};

typedef struct {
	char c;
	char r, g, b;
} asciiChar;

typedef struct {
	unsigned char *imgMat;
	int width, height, channels;
} image;

typedef struct {
	int outWidth, outHeight;
	enum RecStd recStd;
} config;

int imageToAscii(config cfg, image img, asciiChar *asciiMat);
void getLumaAndColor(config cfg, image img, unsigned char *lumaMat, unsigned char *colorMat);
void generateAsciiArt(config cfg, asciiChar *asciiMat, unsigned char *lumaMat, unsigned char *colorMat);
void printAsciiCharMat(asciiChar *asciiMat, int width, int height);
char lumaRec601(char r, char g, char b);
char lumaRec709(char r, char g, char b);

int main(int argc, char **argv) {
	config cfg;
	image img;
	asciiChar *asciiMat;

	if (argc > 0) {
		/*Argument Read (TO DO)*/
		cfg.outWidth = 100;
		cfg.outHeight = 75;
		cfg.recStd = REC_601;
	
		img.imgMat = stbi_load(argv[1], &(img.width), &(img.height), &(img.channels), 3);
		img.channels = 3;
		asciiMat = malloc(cfg.outWidth * cfg.outHeight * sizeof(*asciiMat));
		if (img.imgMat == NULL) {
			printf("Image read error!\n");
			return 1;
		} else if (asciiMat == NULL) {
			printf("Memory allocation error!\n");
			return 1;
		}
		printf("Loaded image:\n");
		printf("Width: %d\n", img.width);
		printf("Height: %d\n", img.height);
		printf("Channels: %d\n", img.channels);
		
		printf("Converting image to ASCII ...\n");
		imageToAscii(cfg, img, asciiMat);
		
		printAsciiCharMat(asciiMat, cfg.outWidth, cfg.outHeight);
		
		stbi_image_free(img.imgMat);
		free(asciiMat);
	} else
		printf("Error, missing arguments!\n");
	return 0;
}

int imageToAscii(config cfg, image img, asciiChar *asciiMat) {
	unsigned char *lumaMat;
	unsigned char *colorMat;
	
	lumaMat = malloc(cfg.outWidth * cfg.outHeight * sizeof(*lumaMat));
	colorMat = malloc(cfg.outWidth * cfg.outHeight * IMG_DEPTH * sizeof(*colorMat));
	if (lumaMat == NULL || colorMat == NULL) {
		printf("Memory allocation error!\n");
		return 1;
	}
	printf("Getting Luma and Color from image ...\n");
	getLumaAndColor(cfg, img, lumaMat, colorMat);
	printf("Generating ASCII art ...\n");
	generateAsciiArt(cfg, asciiMat, lumaMat, colorMat);
	
	free(lumaMat);
	free(colorMat);
	return 0;
}

void getLumaAndColor(config cfg, image img, unsigned char *lumaMat, unsigned char *colorMat) {
	int i, j;
	for (i = 0; i < img.height; i++) {
		for (j = 0; j < img.width; j++) {
			/* Luma */
			if (cfg.recStd == REC_601)
				lumaMat[i*cfg.outWidth+j] += lumaRec601(
					img.imgMat[i*img.width*img.channels+j*img.channels],
					img.imgMat[i*img.width*img.channels+j*img.channels+1], 		
					img.imgMat[i*img.width*img.channels+j*img.channels+2]);
			else if (cfg.recStd == REC_709)
				lumaMat[i*cfg.outWidth+j] += lumaRec709(
					img.imgMat[i*img.width*img.channels+j*img.channels],
					img.imgMat[i*img.width*img.channels+j*img.channels+1],
					img.imgMat[i*img.width*img.channels+j*img.channels+2]);
			/* Color */
			colorMat[i*cfg.outWidth*IMG_DEPTH+j*IMG_DEPTH] = 		
				img.imgMat[i*img.width*img.channels+j*img.channels];
			colorMat[i*cfg.outWidth*IMG_DEPTH+j*IMG_DEPTH+1] =
				img.imgMat[i*img.width*img.channels+j*img.channels+1];
			colorMat[i*cfg.outWidth*IMG_DEPTH+j*IMG_DEPTH+2] =
				img.imgMat[i*img.width*img.channels+j*img.channels+2];
				
			printf("%4d ", i*img.width+j);
		}
	}
	return;
}

void generateAsciiArt(config cfg, asciiChar *asciiMat, unsigned char *lumaMat, unsigned char *colorMat) {
	int i,j;
	if(colorMat == NULL) printf("Color loading error\n");
	for (i = 0; i < cfg.outHeight; i++) {
		for (j = 0; j < cfg.outWidth; j++) {
			if (lumaMat[i*cfg.outWidth+j] < 51)
				asciiMat[i*cfg.outWidth+j].c = ' ';
			else if (lumaMat[i*cfg.outWidth+j] < 102)
				asciiMat[i*cfg.outWidth+j].c = '=';
			else if(lumaMat[i*cfg.outWidth+j] < 153)
				asciiMat[i*cfg.outWidth+j].c = '#';
			else if(lumaMat[i*cfg.outWidth+j] < 204)
				asciiMat[i*cfg.outWidth+j].c = '%';
			else
				asciiMat[i*cfg.outWidth+j].c = '@';
			/*printf("%c ", asciiMat[i*cfg.outWidth+j].c);*/
		}
	}
	return;
}

void printAsciiCharMat(asciiChar *asciiMat, int width, int height) {
	int i, j;
	for (i = 0; i < height; i++) {
		for (j = 0; j < width; j++) {
			/*printf(TRUECOLOR_SEQ "%d;%d;%dm%c", asciiMat[i*width+j].r,
				asciiMat[i*width+j].g, asciiMat[i*width+j].b, asciiMat[i*width+j].c);*/
			printf("%c", asciiMat[i*width+j].c);
		}
		printf("\n");
	}
}

char lumaRec601(char r, char g, char b){
	return 0.299 * r + 0.587 * g + 0.114 * b;
}

char lumaRec709(char r, char g, char b){
	return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}


