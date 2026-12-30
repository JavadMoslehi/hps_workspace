#include <mustbeorganized/RgbColor.h>
//=================================================================================================================================
unsigned int rgbColor_getRGB(unsigned char redValue, unsigned char greenValue, unsigned char blueValue) {
	unsigned int rgb = 0x00000000;
	//printf("rgb: %X\n", redValue << 0);
	//printf("rgb: %X\n", ((redValue << 0) << 8));
	//printf("rgb: %X\n", ((redValue << 0) << 8) | greenValue);
	//printf("rgb: %X\n", (((redValue << 0) << 8) | greenValue) << 8);
	//printf("rgb: %X\n", ((((redValue << 0) << 8) | greenValue) << 8) | blueValue);

	rgb = ((((redValue << 0) << 8) | greenValue) << 8) | blueValue;
	return rgb;
}
unsigned int rgbColor_getORGB(unsigned char opacityValue, unsigned char redValue, unsigned char greenValue, unsigned char blueValue) {
	unsigned int orgb = 0x00000000;
	orgb = ((((((opacityValue << 0) << 8) | redValue) << 8) | greenValue) << 8 | blueValue);
	return orgb;
}
//=================================================================================================================================
unsigned int rgbColor_getColor(unsigned char opacityValue, unsigned int inputRgbColor) {
	unsigned int rgbColor = inputRgbColor;
	rgbColor_setOpacity(&rgbColor, opacityValue);
	return rgbColor;
}
//=================================================================================================================================
int rgbColor_setOpacity(unsigned int* thisRgbColor, unsigned char opacityValue) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	*thisRgbColor |= (unsigned int)((opacityValue << 0) << 24);
	return 0;
}
int rgbColor_setRed(unsigned int* thisRgbColor, unsigned char redValue) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	*thisRgbColor |= (unsigned int)((redValue << 0) << 16);
	return 0;
}
int rgbColor_setGreen(unsigned int* thisRgbColor, unsigned char greenValue) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	*thisRgbColor |= (unsigned int)((greenValue << 0) << 8);
	return 0;
}
int rgbColor_setBlue(unsigned int* thisRgbColor, unsigned char blueValue) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	*thisRgbColor |= (unsigned int)((blueValue << 0) << 0);
	return 0;
}
//=================================================================================================================================
int rgbColor_getOpacity(unsigned int* thisRgbColor, unsigned char* outputOpacity) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	if (outputOpacity == NULL) {
		return -2;
	}
	*outputOpacity = (unsigned char)(((*thisRgbColor) >> 0) >> 24);
	return 0;
}
int rgbColor_getRed(unsigned int* thisRgbColor, unsigned char* outputRed) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	if (outputRed == NULL) {
		return -2;
	}
	*outputRed = (unsigned char)(((*thisRgbColor) >> 0) >> 16);
	return 0;
}
int rgbColor_getGreen(unsigned int* thisRgbColor, unsigned char* outputGreen) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	if (outputGreen == NULL) {
		return -2;
	}
	*outputGreen = (unsigned char)(((*thisRgbColor) >> 0) >> 8);
	return 0;
}
int rgbColor_getBlue(unsigned int* thisRgbColor, unsigned char* outputBlue) {
	if (thisRgbColor == NULL) {
		return -1;
	}
	if (outputBlue == NULL) {
		return -2;
	}
	*outputBlue = (unsigned char)(((*thisRgbColor) >> 0) >> 0);
	return 0;
}
//=================================================================================================================================

//=================================================================================================================================


void rgbColor_demo() {
	unsigned int rgbColor;

	unsigned char opacityValue;
	unsigned char redValue;
	unsigned char greenValue;
	unsigned char blueValue;
	puts("====================1=====================");
	redValue = 0xFF;
	greenValue = 0xFF;
	blueValue = 0xFF;
	opacityValue = 0x98;
	rgbColor = rgbColor_getRGB(redValue, greenValue, blueValue);
	printf("red: %02X, green: %02X, blue: %02X, rgb: %08X\n", redValue, greenValue, blueValue, rgbColor);
	rgbColor = rgbColor_getORGB(opacityValue, redValue, greenValue, blueValue);
	printf("opacity: %02X, red: %02X, green: %02X, blue: %02X, rgb: %08X\n", opacityValue, redValue, greenValue, blueValue, rgbColor);
	puts("====================2=====================");
	redValue = 0xFF;
	greenValue = 0x00;
	blueValue = 0x00;
	opacityValue = 0x34;
	rgbColor = rgbColor_getRGB(redValue, greenValue, blueValue);
	printf("red: %02X, green: %02X, blue: %02X, rgb: %08X\n", redValue, greenValue, blueValue, rgbColor);
	rgbColor = rgbColor_getORGB(opacityValue, redValue, greenValue, blueValue);
	printf("opacity: %02X, red: %02X, green: %02X, blue: %02X, rgb: %08X\n", opacityValue, redValue, greenValue, blueValue, rgbColor);
	puts("====================3=====================");
	redValue = 0x00;
	greenValue = 0xFF;
	blueValue = 0x00;
	opacityValue = 0x59;
	rgbColor = rgbColor_getRGB(redValue, greenValue, blueValue);
	printf("red: %02X, green: %02X, blue: %02X, rgb: %08X\n", redValue, greenValue, blueValue, rgbColor);
	rgbColor = rgbColor_getORGB(opacityValue, redValue, greenValue, blueValue);
	printf("opacity: %02X, red: %02X, green: %02X, blue: %02X, rgb: %08X\n", opacityValue, redValue, greenValue, blueValue, rgbColor);
	puts("====================4=====================");
	redValue = 0x00;
	greenValue = 0x00;
	blueValue = 0xFF;
	opacityValue = 0x87;
	rgbColor = rgbColor_getRGB(redValue, greenValue, blueValue);
	printf("red: %02X, green: %02X, blue: %02X, rgb: %08X\n", redValue, greenValue, blueValue, rgbColor);
	rgbColor = rgbColor_getORGB(opacityValue, redValue, greenValue, blueValue);
	printf("opacity: %02X, red: %02X, green: %02X, blue: %02X, rgb: %08X\n", opacityValue, redValue, greenValue, blueValue, rgbColor);
	puts("====================5=====================");
	redValue = 0xFF;
	greenValue = 0xA2;
	blueValue = 0xC2;
	opacityValue = 0xFF;
	rgbColor = rgbColor_getRGB(redValue, greenValue, blueValue);
	printf("red: %02X, green: %02X, blue: %02X, rgb: %08X\n", redValue, greenValue, blueValue, rgbColor);
	rgbColor = rgbColor_getORGB(opacityValue, redValue, greenValue, blueValue);
	printf("opacity: %02X, red: %02X, green: %02X, blue: %02X, rgb: %08X\n", opacityValue, redValue, greenValue, blueValue, rgbColor);
	puts("====================6=====================");
	redValue = 0x12;
	greenValue = 0x34;
	blueValue = 0x56;
	opacityValue = 0x78;
	rgbColor = rgbColor_getRGB(redValue, greenValue, blueValue);
	printf("red: %02X, green: %02X, blue: %02X, rgb: %08X\n", redValue, greenValue, blueValue, rgbColor);
	rgbColor = rgbColor_getORGB(opacityValue, redValue, greenValue, blueValue);
	fprintf(stdout, "opacity: %02X, red: %02X, green: %02X, blue: %02X, rgb: %08X\n", opacityValue, redValue, greenValue, blueValue, rgbColor);
	puts("====================7=====================");

	rgbColor = 0x00000000;
	opacityValue = 0x12;
	redValue = 0x34;
	greenValue = 0x56;
	blueValue = 0x78;

	rgbColor_setOpacity(&rgbColor, opacityValue);
	fprintf(stdout, "opacity: %02X, red: %02X, green: %02X, blue: %02X, rgb: %08X\n", opacityValue, redValue, greenValue, blueValue, rgbColor);
	rgbColor_setRed(&rgbColor, redValue);
	fprintf(stdout, "opacity: %02X, red: %02X, green: %02X, blue: %02X, rgb: %08X\n", opacityValue, redValue, greenValue, blueValue, rgbColor);
	rgbColor_setGreen(&rgbColor, greenValue);
	fprintf(stdout, "opacity: %02X, red: %02X, green: %02X, blue: %02X, rgb: %08X\n", opacityValue, redValue, greenValue, blueValue, rgbColor);
	rgbColor_setBlue(&rgbColor, blueValue);
	fprintf(stdout, "opacity: %02X, red: %02X, green: %02X, blue: %02X, rgb: %08X\n", opacityValue, redValue, greenValue, blueValue, rgbColor);
	puts("====================8=====================");
	rgbColor_getOpacity(&rgbColor, &opacityValue);
	fprintf(stdout, "opacity: %02X, red: %02X, green: %02X, blue: %02X, rgb: %08X\n", opacityValue, redValue, greenValue, blueValue, rgbColor);
	rgbColor_getRed(&rgbColor, &redValue);
	fprintf(stdout, "opacity: %02X, red: %02X, green: %02X, blue: %02X, rgb: %08X\n", opacityValue, redValue, greenValue, blueValue, rgbColor);
	rgbColor_getGreen(&rgbColor, &greenValue);
	rgbColor_getBlue(&rgbColor, &blueValue);
	fprintf(stdout, "opacity: %02X, red: %02X, green: %02X, blue: %02X, rgb: %08X\n", opacityValue, redValue, greenValue, blueValue, rgbColor);
	puts("====================9=====================");
//	rgbColor = RGB_COLOR_PALE_GOLDEN_ROD;
//	rgbColor_getOpacity(&rgbColor, &opacityValue);
//	rgbColor_getRed(&rgbColor, &redValue);
//	rgbColor_getGreen(&rgbColor, &greenValue);
//	rgbColor_getBlue(&rgbColor, &blueValue);
//	fprintf(stdout, "opacity: %02X, red: %02X, green: %02X, blue: %02X, rgb: %08X\n", opacityValue, redValue, greenValue, blueValue, rgbColor);
//	puts("====================10=====================");
//	fprintf(stdout, "rgbColor: %08X\n", RGB_COLOR_ANTIQUE_WHITE);
//	fprintf(stdout, "rgbColor: %08X\n", rgbColor_getColor(0x12, RGB_COLOR_ANTIQUE_WHITE));

}
//=================================================================================================================================



