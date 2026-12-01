#include <stdio.h>
#include <stdlib.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define TRUECOLOR_SEQ "\033[38;2;" /* [38;2;R;G;Bm */

#define IMG_SIZE 100
#define IMG_DEPTH 3

enum RecStd {
	REC_601,
	REC_709
};

typedef struct {
	char c;
	unsigned char r, g, b;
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
void getLumaAndColor(config cfg, image img, unsigned char *lumaMat);
void generateAsciiArt(config cfg, asciiChar *asciiMat, image img, unsigned char *lumaMat);
void downsizeImage(image img, image *outImg, int width, int height);
void printAsciiCharMat(asciiChar *asciiMat, int width, int height);
char lumaRec601(unsigned char r, unsigned char g, unsigned char b);
char lumaRec709(unsigned char r, unsigned char g, unsigned char b);

int main(int argc, char **argv) {
	config cfg;
	image img;
	asciiChar *asciiMat;

	if (argc > 0) {
		/*Argument Read (TO DO)*/
		cfg.outWidth = atoi(argv[2]);
		cfg.outHeight = atoi(argv[3]);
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
	image dsImage; /*downsizedImage*/
	
	downsizeImage(img, &dsImage, cfg.outWidth, cfg.outHeight);
	
	lumaMat = malloc(dsImage.width * dsImage.height * sizeof(*lumaMat));
	if (lumaMat == NULL) {
		printf("Memory allocation error!\n");
		return 1;
	}
	printf("Getting Luma and Color from image ...\n");
	getLumaAndColor(cfg, dsImage, lumaMat);
	printf("Generating ASCII art ...\n");
	generateAsciiArt(cfg, asciiMat, dsImage, lumaMat);
	free(lumaMat);
	return 0;
}

void getLumaAndColor(config cfg, image img, unsigned char *lumaMat) {
	int i, j;
	for (i = 0; i < img.height; i++) {
		for (j = 0; j < img.width; j++) {
			/* Luma */
			if (cfg.recStd == REC_601){
				lumaMat[i*cfg.outWidth+j] = lumaRec601(
					img.imgMat[i*img.width*img.channels+j*img.channels],
					img.imgMat[i*img.width*img.channels+j*img.channels+1], 		
					img.imgMat[i*img.width*img.channels+j*img.channels+2]);
			} else if (cfg.recStd == REC_709) {
				lumaMat[i*cfg.outWidth+j] = lumaRec709(
					img.imgMat[i*img.width*img.channels+j*img.channels],
					img.imgMat[i*img.width*img.channels+j*img.channels+1],
					img.imgMat[i*img.width*img.channels+j*img.channels+2]);
			}
			//printf("%3d ", lumaMat[i*cfg.outWidth+j]);
		}
		//printf("\n");
	}
	return;
}

void generateAsciiArt(config cfg, asciiChar *asciiMat, image img, unsigned char *lumaMat) {
	int i,j;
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
			asciiMat[i*cfg.outWidth+j].r = img.imgMat[i*img.width*img.channels+j*img.channels];
			//printf("%3d ", asciiMat[i*cfg.outWidth+j].r);
			asciiMat[i*cfg.outWidth+j].g = img.imgMat[i*img.width*img.channels+j*img.channels+1];
			asciiMat[i*cfg.outWidth+j].b = img.imgMat[i*img.width*img.channels+j*img.channels+2];
		}
		//printf("\n");
	}
	return;
}

void downsizeImage(image img, image *outImg, int width, int height) {
	int i, j, idx, curWidth = 0, curHeight = 0;
	double subWidth, subHeight;
	int *tempMat, *areaMat;
	outImg->width = width;
	outImg->height = height;
	outImg->channels = img.channels;
	outImg->imgMat = malloc(width*height*img.channels*sizeof(*(outImg->imgMat)));
	tempMat = calloc(width*height*img.channels, sizeof(*tempMat));
	areaMat = calloc(width*height, sizeof(*areaMat));
	
	subWidth = (double)img.width / width;
	subHeight = (double)img.height / height;
	printf("Downscaling with factor of %.2f %.2f\n", subWidth, subHeight);
	for (i = 0; i < height*subHeight; i++) {
		curWidth = 0;
		if(i >= (curHeight+1) * subHeight)
			curHeight++;
		for (j = 0; j < width*subWidth; j++) {
			//printf("%d ? %.2f |",j , (curWidth) * subWidth);
			if(j >= (curWidth+1) * subWidth) // 0 
				curWidth++;
			areaMat[curHeight*width+curWidth]++;
			idx = curHeight*width*img.channels+curWidth*img.channels;
			tempMat[idx] += img.imgMat[i*img.width*img.channels+j*img.channels];
			tempMat[idx+1] += img.imgMat[i*img.width*img.channels+j*img.channels+1];
			tempMat[idx+2] += img.imgMat[i*img.width*img.channels+j*img.channels+2];
		}
	}
	for (i = 0; i < height; i++) {
		for (j = 0; j < width; j++) {
			idx = i*width*img.channels+j*img.channels;
			outImg->imgMat[idx] = tempMat[idx] / areaMat[i*width+j];
			//printf("%d ", tempMat[idx] / areaMat[i*width+j]);
			outImg->imgMat[idx+1] = tempMat[idx+1] / areaMat[i*width+j];
			outImg->imgMat[idx+2] = tempMat[idx+2] / areaMat[i*width+j];
		}
		//printf("\n");
	}
	free(tempMat);
	return;
}

void printAsciiCharMat(asciiChar *asciiMat, int width, int height) {
	int i, j;
	for (i = 0; i < height; i++) {
		for (j = 0; j < width; j++) {
			printf(TRUECOLOR_SEQ "%d;%d;%dm%c", asciiMat[i*width+j].r,
				asciiMat[i*width+j].g, asciiMat[i*width+j].b, asciiMat[i*width+j].c);
			//printf("%c", asciiMat[i*width+j].c);
		}
		printf("\n");
	}
}

char lumaRec601(unsigned char r, unsigned char g, unsigned char b){
	return 0.299 * r + 0.587 * g + 0.114 * b;
}

char lumaRec709(unsigned char r, unsigned char g, unsigned char b){
	return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}


