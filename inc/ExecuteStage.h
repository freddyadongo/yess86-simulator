#include "PipeRegArray.h"
#include "Stage.h"

#ifndef EXECUTESTAGE_H
#define EXECUTESTAGE_H
class ExecuteStage : public Stage {
   private:
      // M_bubble data member
         bool m_bubble;

    // TODO: provide declarations for new methods
      uint64_t aluA(uint64_t E_icode, uint64_t valA, uint64_t valC);
      uint64_t aluB(uint64_t E_icode, uint64_t valB);
      uint64_t alufun(uint64_t E_icode, uint64_t ifun);
      bool set_cc(uint64_t E_icode, PipeReg * wreg);
      uint64_t dstE(uint64_t E_icode, uint64_t cnd, uint64_t dstE);
      uint64_t ALU(uint64_t aluA, uint64_t aluB, uint64_t alufun);
      void CC(uint64_t aluA, uint64_t aluB, uint64_t alufun, uint64_t valE);
      uint64_t cond(uint64_t E_icode, uint64_t ifun);
      bool calculateControlSignals(PipeReg * wreg);
   public:
    // These are the only methods called outside of the class
    bool doClockLow(PipeRegArray* pipeRegs);
    void doClockHigh(PipeRegArray* pipeRegs);
    void setMInput(PipeReg* mreg, uint64_t stat, uint64_t E_icode,
                           uint64_t cnd, uint64_t valE, uint64_t valA,
                            uint64_t dstE, uint64_t dstM);
};
#endif