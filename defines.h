/*-------------------------------------------------------------------
File: defines.h
Purpose: Provide macros for setting, clearing, toggling, writing,
         and reading individual bits or groups of bits in registers.
---------------------------------------------------------------------*/

// Set bit BP in WORD to 1
#define SETBIT(WORD,BP) WORD|=1<<BP

// Clear bit BP in WORD by setting it to 0
#define CLRBIT(WORD,BP) WORD&=~(1<<BP)

// Toggle bit BP in WORD
#define CPLBIT(WORD,BP) WORD^=(1<<BP)

// Write the value BIT into bit position BP in WORD
#define WRITEBIT(WORD,BP,BIT) WORD=((WORD&~(1<<BP))|(BIT<<BP))

// Write the four-bit value NIBBLE into WORD, starting at bit SBP
#define WRITENIBBLE(WORD,SBP,NIBBLE) WORD=((WORD&~(0xf<<SBP))|(NIBBLE<<SBP))

// Write the eight-bit value BYTE into WORD, starting at bit SBP
#define WRITEBYTE(WORD,SBP,BYTE) WORD=((WORD&~(0xff<<SBP))|(BYTE<<SBP))

// Write the sixteen-bit value HWORD into WORD, starting at bit SBP
#define WRITEHWORD(WORD,SBP,HWORD) WORD=((WORD&~(0xffff<<SBP))|(HWORD<<SBP))

// Read bit BP from WORD; the result is either 0 or 1
#define READBIT(WORD,BP) ((WORD>>BP)&1)

// Write MASK directly to REG; this does not perform a read-modify-write
#define CLEARBYTE(REG,MASK) REG = MASK