#include "DecodeStage.h"
#include "M.h"
#include "PipeRegArray.h"
#include "D.h"
#include "E.h"
#include "Instruction.h"
#include "PipeReg.h"
#include "RegisterFile.h"
#include "W.h"


/*
 * doClockLow
 *
 * Performs the Decode stage combinational logic that is performed when
 * the clock edge is low.
 *
 * @param: pipeRegs - array of the pipeline register
                      (F, D, E, M, W instances)
 */
bool DecodeStage::doClockLow(PipeRegArray* pipeRegs) { 
    // 1) get values from D register 
    // 2) calls setInput passing it those values plus others it cant get from D reg
    PipeReg * dreg = pipeRegs->getDecodeReg();
    PipeReg * ereg = pipeRegs->getExecuteReg();
    PipeReg * mreg = pipeRegs->getMemoryReg();
    PipeReg * wreg = pipeRegs->getWritebackReg();

    uint64_t stat = dreg->get(D_STAT);
    uint64_t icode = dreg->get(D_ICODE);
    uint64_t ifun = dreg->get(D_IFUN);
    uint64_t valC = dreg->get(D_VALC);
    uint64_t rA = dreg->get(D_RA);
    uint64_t rB = dreg->get(D_RB);
    uint64_t valP = dreg->get(D_VALP);

    uint64_t srcA = d_srcA(icode, rA);
    uint64_t srcB = d_srcB(icode, rB);
    uint64_t dstE = d_dstE(icode, rB);
    uint64_t dstM = d_dstM(icode, rA);

    Stage::d_srcA = srcA;
    Stage::d_srcB = srcB;

    bool error = false;
    RegisterFile* regFile = RegisterFile::getInstance();
    uint64_t rvalA = regFile->readRegister(srcA, error);
    uint64_t rvalB = regFile->readRegister(srcB, error);

    uint64_t valA = d_valA (rvalA, srcA, icode, valP, mreg, wreg);
    uint64_t valB = d_valB (rvalB, srcB, mreg, wreg);

    E_bubble = calculateControlSignals(ereg);
    
    setEInput(ereg, stat, icode, ifun, valC, valA, valB, dstE, dstM, srcA, srcB);
    return false; 
}

/* doClockHigh
 *
 * applies the appropriate control signal to the E register instance
 *
 * @param: pipeRegs - array of the pipeline register (F, D, E, M, W instances)
 */
void DecodeStage::doClockHigh(PipeRegArray* pipeRegs) {

    PipeReg * ereg = pipeRegs->getExecuteReg();
    if (E_bubble) {
        ((E *)ereg)->bubble();
    }
    else {
        ereg->normal();
    }
}

/*
* setEInput
 * provides the input to potentially be stored in the D register
 * during doClockHigh
 *
 * @param: ereg - pointer to the E register instance
 * @param: stat - value to be stored in the stat pipeline register within E
 * @param: icode - value to be stored in the icode pipeline register within E
 * @param: ifun - value to be stored in the ifun pipeline register within E
 * @param: valC - value to be stored in the valC pipeline register within E
 * @param: valA - value to be stored in the valA pipeline register within E
 * @param: valB - value to be stored in the valB pipeline register within E
 * @param: srcA - source register A value
 * @param: srcB - source register B value
*/
void DecodeStage::setEInput(PipeReg* ereg, uint64_t stat, uint64_t icode,
                            uint64_t ifun, uint64_t valC, uint64_t valA,
                            uint64_t valB, uint64_t dstE, uint64_t dstM,
                            uint64_t srcA, uint64_t srcB) {
    ereg->set(E_STAT, stat);
    ereg->set(E_ICODE, icode);
    ereg->set(E_IFUN, ifun);
    ereg->set(E_VALC, valC);
    ereg->set(E_VALA, valA);
    ereg->set(E_VALB, valB);
    ereg->set(E_DSTE, dstE);
    ereg->set(E_DSTM, dstM);
    ereg->set(E_SRCA, srcA);
    ereg->set(E_SRCB, srcB);
}

/*
* d_srcA
 * Determines the source register A value
 *
 * @param: D_icode - value to be stored in the icode pipeline register
 * @param: D_rA - source register A value
 * 
*/
uint64_t DecodeStage::d_srcA(uint64_t D_icode, uint64_t D_rA) {
    if (D_icode == Instruction::IOPQ || D_icode == Instruction::IRMMOVQ ||
        D_icode == Instruction::IRRMOVQ || D_icode == Instruction::IPUSHQ) {
        return D_rA;
    }
    else if (D_icode == Instruction::IPOPQ || D_icode == Instruction::IRET) {
        return RegisterFile::rsp;
    }
    else {
        return RegisterFile::RNONE;
    }
}

/*
* d_srcB
 * Determines the source register B value
 *
 * @param: D_icode - value to be stored in the icode pipeline register
 * @param: D_rB - register B value
 * 
*/
uint64_t DecodeStage::d_srcB(uint64_t D_icode, uint64_t D_rB) {
    if (D_icode == Instruction::IOPQ || D_icode == Instruction::IRMMOVQ ||
        D_icode == Instruction::IMRMOVQ || D_icode == Instruction::IADDQ) {
        return D_rB;
    }
    else if (D_icode == Instruction::IPUSHQ || D_icode == Instruction::IPOPQ ||
             D_icode == Instruction::ICALL || D_icode == Instruction::IRET) {
        return RegisterFile::rsp;
    }
    else {
        return RegisterFile::RNONE;
    }
}

/*
* d_dstE
 * Determines the destination register
 *
 * @param: D_icode - value to be stored in the icode pipeline register
 * @param: D_rB - register B value
 * 
 * @return 
*/
uint64_t DecodeStage::d_dstE(uint64_t D_icode, uint64_t D_rB) {
    if (D_icode == Instruction::IRRMOVQ || D_icode == Instruction::IIRMOVQ 
        || D_icode == Instruction::IOPQ || D_icode == Instruction::IADDQ) {
        return D_rB;
    }
    else if (D_icode == Instruction::IPUSHQ || D_icode == Instruction::IPOPQ || 
             D_icode == Instruction::ICALL || D_icode == Instruction::IRET) {
        return RegisterFile::rsp;
    }
    else {
        return RegisterFile::RNONE;
    }
}

/*
* d_dstM
 * Determine the destination register
 *
 * @param: D_icode - value to be stored in the icode pipeline register
 * @param: D_rA - register A value
 * 
 * @return value to be stored in D_rA els
*/
uint64_t DecodeStage::d_dstM(uint64_t D_icode, uint64_t D_rA) {
    if (D_icode == Instruction::IMRMOVQ || D_icode == Instruction::IPOPQ) {
        return D_rA;
    }
    else {
        return RegisterFile::RNONE;
    }
}

/*
* d_valA
 * store value of valA in the E register
 *
 * @param: rvalA - source A value from register
 * @param: srcA - source register A value
 * @param: D_icode - value to be stored in the icode pipeline register
 * @param: D_valP - valP instruction value
 * @param: mreg - pointer to the M register instance
 * @param: wreg - pointer to the W register instance
 *
 * @return value to be stored in valA else 0 if srcA is RNONE
*/
uint64_t DecodeStage::d_valA (uint64_t rvalA, uint64_t srcA,
                              uint64_t D_icode, uint64_t D_valP,
                              PipeReg* mreg, PipeReg* wreg) {

    if (D_icode == Instruction::ICALL || D_icode == Instruction::IJXX) {
        return D_valP;
    }
    else if (srcA == RegisterFile::RNONE) {
        return 0;
    }
    else if (srcA == e_dstE) {
        return e_valE;
    }
    else if (srcA == mreg->get(M_DSTM)) {
        return m_valM;
    }
    else if (srcA == mreg->get(M_DSTE)) {
        return mreg->get(M_VALE);
    }
    else if (srcA == wreg->get(W_DSTM)) {
        return wreg->get(W_VALM);
    }
    else if (srcA == wreg->get(W_DSTE)) {
        return wreg->get(W_VALE);
    }
        
    return rvalA;    
}

/*
* d_valB
 * Store the value of valB in the E register
 *  
 *
 * @param: rvalB - value of srcB read from the register
 * @param: mreg - pointer to the M register instance
 * @param: wreg - pointer to the W register instance
*/
uint64_t DecodeStage::d_valB (uint64_t rvalB, uint64_t srcB,
                              PipeReg* mreg, PipeReg* wreg) {

    if (srcB == RegisterFile::RNONE) { 
        return 0;
    }
    else if (srcB == e_dstE) {
        return e_valE;
    }
    else if (srcB == mreg->get(M_DSTM)) {
        return m_valM;
    }
    else if (srcB == mreg->get(M_DSTE)) {
        return mreg->get(M_VALE);
    }
    else if (srcB == wreg->get(W_DSTM)) {
        return wreg->get(W_VALM);
    }
    else if (srcB == wreg->get(W_DSTE)) {
        return wreg->get(W_VALE);
    }

    return rvalB;
}

/*
 * calculateControlSignals
 * determines the value of E_bubble
 *
 * @param: ereg - pointer to the E register instance
 * 
*/
bool DecodeStage::calculateControlSignals (PipeReg * ereg) {
   uint64_t E_icode = ereg->get(E_ICODE);
   uint64_t E_dstM = ereg->get(E_DSTM);

    return ((E_icode == Instruction::IJXX && !Stage::e_Cnd) ||
            ((E_icode == Instruction::IMRMOVQ || 
              E_icode == Instruction::IPOPQ)  &&
            (E_dstM == Stage::d_srcA || E_dstM == Stage::d_srcB)));

}
