#include "library.h"

#include <iostream>
#include <fstream>
//for c based implementation
#include <stdio.h>
#include <stdlib.h>

const unsigned int START_ADDRESS = 0x200;

void Chip8::LoadROM(const char* filename) {
    //open file in binary
    FILE* file = fopen(filename,"rb"); //file is a pointer

    //if the file opened without errors and isnt empty
    if (file != NULL) {
        //go to the end of the file
        fseek(file, 0 , SEEK_END);

        //As we are now at the end of the file we can use the pointer location to find the file size
        size_t size = ftell(file);

        //go to the beginning again
        rewind(file);

        //Allocate the buffer to accommodate hte whole file
        char* buffer = (char*) malloc(size);
        //Read the whole file into the buffer
        fread(buffer,1 ,size ,file);

        //close the file
        fclose(file);

        //Copy the buffer into the CHIP-8 Memory
        for (size_t i =0 ; i<size ; i++) {
            memory[START_ADDRESS+i] =buffer[i];
        }
        free(buffer);
    }


}
//Chip8 Constructor
Chip8::Chip8()
{
    //Initialize PC
    pc = START_ADDRESS;
}
//Loading the fonts 
//there are 16 characters that ROM's expected 
const unsigned int FONTSET_SIZE =80;

uint8_t fontset[FONTSET_SIZE] = {
	0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
	0x20, 0x60, 0x20, 0x20, 0x70, // 1
	0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
	0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
	0x90, 0x90, 0xF0, 0x10, 0x10, // 4
	0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
	0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
	0xF0, 0x10, 0x20, 0x40, 0x40, // 7
	0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
	0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
	0xF0, 0x90, 0xF0, 0x90, 0x90, // A
	0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
	0xF0, 0x80, 0x80, 0x80, 0xF0, // C
	0xE0, 0x90, 0x90, 0x90, 0xE0, // D
	0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
	0xF0, 0x80, 0xF0, 0x80, 0x80  // F

};

//Now load the fonset into Chip8 Memory 
const unsigned int FONTSET_START_ADDRESS = 0x50;

Chip8::Chip8(){
    //load Fonts in memory
    for(unsigned int  i =0 ; i<FONTSET_SIZE;i++){
        memory[FONTSET_START_ADDRESS +i] =fontset[i];
    }
}