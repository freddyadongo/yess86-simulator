#ifndef FETCHSTAGE_H
#define FETCHSTAGE_H

#include <cstdint>
#include "PipeReg.h"
#include "PipeRegArray.h"
#include "Stage.h"

class FetchStage : public Stage {
   private:
    // Pipeline control signals
    bool F_stall = false;
    bool D_stall = false;
    bool D_bubble = false;

    // Program counter selection and prediction
    uint64_t selectPC(PipeRegArray* pipeRegs);
    uint64_t predictPC(uint64_t icode, uint64_t valC, uint64_t valP);
    uint64_t PCincrement(uint64_t f_pc, bool needRegIds, bool needValC);

    // Instruction decoding and memory access
    bool needRegIds(uint64_t icode);
    bool needValC(uint64_t icode);

    void getRegIds(bool needregId, uint64_t f_pc, uint64_t& rA,
                   uint64_t& rB, bool& mem_error);

    uint64_t getValC(bool needvalC, bool needregId, uint64_t f_pc,
                     bool& mem_error);

    // Instruction validation and exception handling
    bool instrValid(uint64_t icode);
    uint64_t fStat(bool mem_error, bool instr_valid, uint64_t icode);

    // Pipeline control logic
    bool calculateFStall(PipeRegArray* pipeRegs);
    bool calculateDStall(PipeRegArray* pipeRegs);
    bool calculateDBubble(PipeRegArray* pipeRegs);
    void calculateControlSignals(PipeRegArray* pipeRegs);

    // Updates the inputs to the Decode pipeline register
    void setDInput(PipeReg* dreg, uint64_t stat, uint64_t icode,
                   uint64_t ifun, uint64_t rA, uint64_t rB,
                   uint64_t valC, uint64_t valP);

   public:
    // Performs Fetch stage operations during each clock cycle
    bool doClockLow(PipeRegArray* pipeRegs);
    void doClockHigh(PipeRegArray* pipeRegs);
};

#endif