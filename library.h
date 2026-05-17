#ifndef UNTITLED_LIBRARY_H
#define UNTITLED_LIBRARY_H
#include <cstdint>
class Chip8 {
public :
    uint8_t registers[16]{};
    uint8_t memory[4096]{}; //{} initializes whole array to 0
    uint16_t index{};
    uint16_t  pc{};
    uint16_t stack[16]{};
    uint8_t sp{};
    uint8_t delayTimer{};
    uint8_t soundTimer{};
    uint8_t keypad[16]{};
    uint32_t video[64*32]{};
    uint16_t opcode;
    const unsigned int START_ADDRESS = 0x200;

    //Chip8 Constructor
    Chip8() ;

    void LoadROM(const char* filename);
};

#endif // UNTITLED_LIBRARY_H
