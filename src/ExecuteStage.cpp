#include <cstdint>

#include "E.h"
#include "M.h"
#include "W.h"
#include "ExecuteStage.h"
#include "PipeRegArray.h"
#include "PipeReg.h"
#include "RegisterFile.h"
#include "Instruction.h"
#include "Stage.h"
#include "Status.h"
#include "Tools.h"

/*
 * doClockLow
 *
 * Performs the Execute stage combinational logic that is performed when
 * the clock edge is low.
 *
 * @param: pipeRegs - array of the pipeline register
                      (F, D, E, M, W instances)
 */
bool ExecuteStage::doClockLow(PipeRegArray* pipeRegs) {
    PipeReg* ereg = pipeRegs->getExecuteReg();
    PipeReg* mreg = pipeRegs->getMemoryReg();
    PipeReg* wreg = pipeRegs->getWritebackReg();

    uint64_t stat = ereg->get(E_STAT);
    uint64_t E_icode = ereg->get(E_ICODE);
    uint64_t ifun = ereg->get(E_IFUN);
    uint64_t valA = ereg->get(E_VALA);
    uint64_t valB = ereg->get(E_VALB);
    uint64_t valC = ereg->get(E_VALC);
    uint64_t dstM = ereg->get(E_DSTM);

    //uint64_t m_stat = mreg->get(M_STAT);
    //uint64_t w_stat = wreg->get(W_STAT);

    uint64_t a = aluA(E_icode, valA, valC);
    uint64_t b = aluB(E_icode, valB);
    uint64_t fun = alufun(E_icode, ifun);

    e_Cnd = cond (E_icode, ifun);
    e_valE = ALU(a, b, fun);
    e_dstE = dstE(E_icode, e_Cnd, ereg->get(E_DSTE));


    if (set_cc(E_icode, wreg)) {
        CC(a, b, fun, e_valE);
    }

    m_bubble = calculateControlSignals(wreg);

    setMInput(mreg, stat, E_icode, e_Cnd, e_valE, valA, e_dstE, dstM);

    return false;
}

/* doClockHigh
 *
 * applies the appropriate control signal to the M register instance
 *
 * @param: pipeRegs - array of the pipeline register (F, D, E, M, W instances)
 */
void ExecuteStage::doClockHigh(PipeRegArray* pipeRegs) {
    
    PipeReg* mreg = pipeRegs->getMemoryReg();

    if (m_bubble == false) {
        mreg->normal();
    }
    else {
        ((M *)mreg) -> bubble();
    }
    
}

/*
* setMInput
* provides the input to potentially be stored in the E register
* during doClockHigh
*
* @param: mreg - pointer to the M register instance
* @param: stat - value to be stored in the stat pipeline register
* @param: E_icode - value to be stored in the icode pipeline register
* @param: cnd - value to be stored in the valC pipeline register
* @param: valE - value to be stored in the valE pipeline register
* @param: valA - value to be stored in the valA pipeline register
* @param: dstE - value to be stored in the valC pipeline register
* @param: dstM - value to be stored in the valC pipeline register
*/
void ExecuteStage::setMInput(PipeReg* mreg, uint64_t stat, uint64_t E_icode,
                           uint64_t cnd, uint64_t valE, uint64_t valA,
                            uint64_t dstE, uint64_t dstM) {
    mreg->set(M_STAT, stat);
    mreg->set(M_ICODE, E_icode);
    mreg->set(M_CND, cnd);
    mreg->set(M_VALE, valE);
    mreg->set(M_VALA, valA);
    mreg->set(M_DSTE, dstE);
    mreg->set(M_DSTM, dstM);
}

/*
* aluA
* Calculate the value of ALU A
* 
* @param: E_icode - value to be stored in the icode pipeline register
* @param: valA - value to be stored in the valA pipeline register
* @param: valC - value to be stored in the valC pipeline register
*/
uint64_t ExecuteStage::aluA(uint64_t E_icode, uint64_t valA, uint64_t valC) {
    if (E_icode == Instruction::IRRMOVQ ||
        E_icode == Instruction::IOPQ) {
        return valA;
    }

    if (E_icode == Instruction::IIRMOVQ ||
        E_icode == Instruction::IRMMOVQ ||
        E_icode == Instruction::IMRMOVQ ||
        E_icode == Instruction::IADDQ) {
        return valC;
    }

    if (E_icode == Instruction::ICALL ||
        E_icode == Instruction::IPUSHQ) {
        return static_cast<uint64_t>(-8LL);
    }

    if (E_icode == Instruction::IRET ||
        E_icode == Instruction::IPOPQ) {
        return 8;
    }

    return 0;
}

/*
* aluB
* Calculate the value of ALU B
* 
* @param: E_icode - value to be stored in the icode pipeline register
* @param: valB - value to be stored in the valB pipeline register
*/
uint64_t ExecuteStage::aluB(uint64_t E_icode, uint64_t valB){
    if (E_icode == Instruction::IRMMOVQ ||
        E_icode == Instruction::IMRMOVQ ||
        E_icode == Instruction::IOPQ ||
        E_icode == Instruction::ICALL ||
        E_icode == Instruction::IPUSHQ ||
        E_icode == Instruction::IRET ||
        E_icode == Instruction::IPOPQ ||
        E_icode == Instruction::IADDQ) {
        return valB;
    }

    if (E_icode == Instruction::IRRMOVQ ||
        E_icode == Instruction::IIRMOVQ) {
        return 0;
    }

    return 0;
}

/*
* alufun
* Determines what ALU operation to perform
* 
* @param: E_icode - value to be stored in the icode pipeline register
* @param: ifun - value to be stored in the ifun pipeline register
*/
uint64_t ExecuteStage::alufun(uint64_t E_icode, uint64_t ifun) {
    if (E_icode == Instruction::IOPQ) {
        return ifun;
    }

    return Instruction::ADDQ;
}

/*
* set_cc
* set the condition codes
*
* @param: E_icode - value to be stored in the icode pipeline register
* @param: wreg - pointer to the W register
*/
bool ExecuteStage::set_cc(uint64_t E_icode, PipeReg * wreg) {

    uint64_t w_stat = wreg->get(W_STAT);

    return (E_icode == Instruction::IOPQ || E_icode == Instruction::IADDQ) && 
           (Stage::m_stat != Status::SADR && Stage::m_stat != Status::SINS && Stage::m_stat != Status::SHLT) &&
           (w_stat != Status::SADR && w_stat != Status::SINS && w_stat != Status::SHLT);
}

uint64_t ExecuteStage::dstE(uint64_t E_icode, uint64_t cnd, uint64_t dstE) {
    if (E_icode == Instruction::IRRMOVQ && !cnd) {
        return RegisterFile::RNONE;
    }

    return dstE;
}

/*
* ALU
* Execute the ALU operation 
* 
* @param: aluA, aluB - ALU inputs
* @param: alufun - ALU function
*/
uint64_t ExecuteStage::ALU(uint64_t aluA, uint64_t aluB, uint64_t alufun) {

    if (alufun == Instruction::ADDQ) {
        return aluB + aluA;
    }

    if (alufun == Instruction::SUBQ) {
        return aluB - aluA;
    }

    if (alufun == Instruction::ANDQ) {
        return aluB & aluA;
    }

    if (alufun == Instruction::XORQ) {
        return aluB ^ aluA;
    }

    return 0;
}

/*
* CC
* Calculate condition codes.
* 
*@param: aluA, aluB - ALU inputs
*@param: alufun - ALU function
*@param: valE - ALU input
*/
void ExecuteStage::CC(uint64_t aluA, uint64_t aluB,
                      uint64_t alufun, uint64_t valE) {
    bool error = false;

    bool zf = (valE == 0);
    bool sf = Tools::sign(valE);
    bool of = false;

    if (alufun == Instruction::ADDQ) {
        of = Tools::addOverflow(aluA, aluB);
    } 
    else if (alufun == Instruction::SUBQ) {
        of = Tools::subOverflow(aluA, aluB);
    }

    cc->setConditionCode(zf, ConditionCodes::ZF, error);
    cc->setConditionCode(sf, ConditionCodes::SF, error);
    cc->setConditionCode(of, ConditionCodes::OF, error);
}

/*
* cond
* 
* Take input the icode and the ifun and return the value of e_Cnd
*
* @param: E_icode - value to be stored in the icode pipeline register
* @param: ifun - value to be stored in the ifun pipeline register
*
 */
uint64_t ExecuteStage::cond(uint64_t E_icode, uint64_t ifun) {

    if (E_icode != Instruction::IJXX && E_icode != Instruction::ICMOVXX) {
        return 0;
    }
    
    bool error = false;
    bool sf = cc->getConditionCode(ConditionCodes::SF, error);
    bool of = cc->getConditionCode(ConditionCodes::OF, error);
    bool zf = cc->getConditionCode(ConditionCodes::ZF, error);

    switch (ifun) {
        case 0:
            return 1;
        case 1:
            return (sf ^ of) | zf;
        case 2:
            return (sf ^ of);
        case 3:
            return zf;
        case 4:
            return !zf;
        case 5:
            return !(sf ^ of);
        case 6:
            return !(sf ^ of) && !zf;
        default:
            return 0;
    }
}

/*
* calculateControlSignals
* determines the value of M_bubble
*
* @param: wreg - pointer to the W register instance
*
*/
bool ExecuteStage::calculateControlSignals(PipeReg * wreg) {
    uint64_t w_stat = wreg->get(W_STAT);

    return (m_stat == Status::SADR || m_stat == Status::SINS || m_stat == Status::SHLT) ||
           (w_stat == Status::SADR || w_stat == Status::SINS || w_stat == Status::SHLT);
}