#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define HEADER_SIZE 54
void embedMessage(FILE *inFile, FILE *outFile, const char *message) {
    unsigned char header[HEADER_SIZE];
    fread(header, sizeof(unsigned char), HEADER_SIZE, inFile);
    fwrite(header, sizeof(unsigned char), HEADER_SIZE, outFile);
    unsigned char pixel;
    unsigned char ch;
    long msgLen = strlen(message) + 1;
    int msgIndex = 0, bitIndex = 0;
    while (fread(&pixel, sizeof(unsigned char), 1, inFile) == 1) {
        pixel = pixel & 0xFE;
        if (msgIndex < msgLen) {
            ch = message[msgIndex];
            unsigned char bit = (ch >> (7 - bitIndex)) & 1;
            pixel |= bit;
            bitIndex++;
            if (bitIndex == 8) {
                bitIndex = 0;
                msgIndex++;
            }
        }
        fwrite(&pixel, sizeof(unsigned char), 1, outFile);
    }
    printf("\n Message embedded successfully in new image (old bits cleared)\n");
}
void extractMessage(FILE *imageFile) {
    unsigned char header[HEADER_SIZE];
    fread(header, sizeof(unsigned char), HEADER_SIZE, imageFile);
    unsigned char pixel;
    char message[1000];
    int bitCount = 0, msgIndex = 0;
    unsigned char ch = 0;
    while (fread(&pixel, sizeof(unsigned char), 1, imageFile) == 1) {
        ch = (ch << 1) | (pixel & 1);
        bitCount++;
        if (bitCount == 8) {
            if (ch == '\0') break;
            message[msgIndex++] = ch;
            bitCount = 0;
            ch = 0;
        }
    }
    message[msgIndex] = '\0';
    printf("\n Extracted Message: %s\n", message);
}
int main() {
    int choice;
    char inputImage[300], outputImage[300], message[1000];
    printf("=== LSB Image Steganography (1-bit fixed version) ===\n");
    printf("1. Embed Message\n2. Extract Message\nChoose: ");
    scanf("%d", &choice);
    getchar();
    if (choice == 1) {
        printf("Enter input BMP image path: ");
        scanf("%[^\n]", inputImage);
        getchar();
        printf("Enter output image name : ");
        scanf("%[^\n]", outputImage);
        getchar();
        printf("Enter message to embed: ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = '\0';
        FILE *inFile = fopen(inputImage, "rb");
        if (!inFile) {
            printf(" Error: Could not open input image.\n");
            return 1;
        }
        FILE *outFile = fopen(outputImage, "wb");
        if (!outFile) {
            printf(" Error: Could not create output file.\n");
            fclose(inFile);
            return 1;
        }
        embedMessage(inFile, outFile, message);
        fclose(inFile);
        fclose(outFile);
        printf("\n Opening stego image...\n");
        char command[400];
        sprintf(command, "start %s", outputImage);
        system(command);
    }
    else if (choice == 2) {
        printf("Enter BMP image file path: ");
        scanf("%[^\n]", inputImage);
        FILE *imageFile = fopen(inputImage, "rb");
        if (!imageFile) {
            printf(" Error: Could not open image.\n");
            return 1;
        }
        extractMessage(imageFile);
        fclose(imageFile);
    }
    else {
        printf("Invalid choice.\n");
    }
    return 0;
}
