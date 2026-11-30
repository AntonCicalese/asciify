#include <stdio.h>

#define IMG_SIZE 100
#define IMG_DEPTH 3

enum RecStd {
	REC_601,
	REC_709
};

typedef struct {
	int inWidth, inHeight;
	int outWidth, outHeight;
	RecStd recStd;
} config;

void imageToAscii(config cfg, int *imageMat, char *asciiMat);
void getLuma(config cfg, int *imageMat, int *lumaMat);
double lumaRec601();
double lumaRec709();

int main(int argc, char **argv) {
	config cfg;
	int *imageMat;
	char *asciiMat;

	/*Argument Read (TO DO)*/
	cfg.outWidth = 40;
	cfg.outHeight = 20;
	cfg.recStd = REC_601;
	
	imageMat = malloc(IMG_SIZE*IMG_SIZE*IMG_DEPTH*sizeof(*imageMat));
	asciiMat = malloc(cfg.outWidth * cfg.outHeight * sizeof(*asciiMat));
	if (imageMat == NULL || asciiMat == NULL) {
		printf("Memory allocation error!\n");
		return 1;
	}
	
	imageToAscii(cfg, imageMat, asciiMat);

	free(imageMat)
	free(asciiMat)
	return 0;
}

void imageToAscii(config cfg, int *imageMat, char *asciiMat) {
	int *lumaMat;
	
	lumaMat = malloc(IMG_SIZE*IMG_SIZE*sizeof(*lumaMat));
	if (lumaMat == NULL) {
		printf("Memory allocation error!\n");
		return 1;
	}
	
	getLuma(cfg, imageMat, lumaMat);
	
	free(lumaMat);
	return;
}

void getLuma(config cfg, int *imageMat, int *lumaMat) {
	int i, j, k;
	for (i = 0; i < cfg.inHeight; i++) {
		for (j = 0; j < cfg.inWidth; i++) {
			if (cfg.recStd == REC_601)
				lumaMat[i][j] += lumaRec601(imageMat[i][j][0],
								imageMat[i][j][1], imageMat[i][j][2]);
			else if (cfg.recStd == REC_709)
				lumaMat[i][j] += lumaRec709(imageMat[i][j][0],
								imageMat[i][j][1], imageMat[i][j][2]);
		}
	}
	return;
}

double lumaRec601(int r, int g, int b){
	return 0.299 * r + 0.587 * g + 0.114 * b;
}

double lumaRec709(int r, int g, int b){
	return 0.2126 * r + 0.7152 * g + 0.0722 * b;
}
