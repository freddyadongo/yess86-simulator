#include <cstdint>
#include "D.h"
#include "F.h"
#include "FetchStage.h"
#include "Instruction.h"
#include "Memory.h"
#include "PipeReg.h"
#include "PipeRegArray.h"
#include "RegisterFile.h"
#include "Status.h"
#include "M.h"
#include "W.h"
#include "Tools.h"
#include "E.h"

/*
 * doClockLow
 *
 * Performs the Fetch stage combinational logic that is performed when
 * the clock edge is low.
 *
 * @param: pipeRegs - array of the pipeline register
                      (F, D, E, M, W instances)
 */
bool FetchStage::doClockLow(PipeRegArray* pipeRegs) {
    PipeReg* freg = pipeRegs->getFetchReg();
    PipeReg* dreg = pipeRegs->getDecodeReg();
    bool mem_error = false;
    uint64_t icode = Instruction::INOP, ifun = Instruction::FNONE;
    uint64_t rA = RegisterFile::RNONE, rB = RegisterFile::RNONE;
    uint64_t valC = 0, valP = 0, stat = Status::SAOK, predPC = 0;
    bool needvalC = false;
    bool needregId = false;
    uint64_t f_pc = selectPC(pipeRegs);
    uint8_t instrByte = mem->getByte(f_pc, mem_error);

    if (mem_error) {
        icode = Instruction::INOP;
        ifun = Instruction::FNONE;
    } else {
        icode = Tools::getBits(instrByte, 4, 7);
        ifun = Tools::getBits(instrByte, 0, 3);
    }

        needvalC = needValC(icode);
        needregId = needRegIds(icode);
    getRegIds(needregId, f_pc, rA, rB, mem_error);
        valC = getValC(needvalC, needregId, f_pc, mem_error);

    if (mem_error) {
        icode = Instruction::INOP;
        ifun = Instruction::FNONE;
    }

    bool instr_valid = instrValid(icode);
        stat = fStat(mem_error, instr_valid, icode);
        valP = PCincrement(f_pc, needregId, needvalC);
        predPC = predictPC(icode, valC, valP);
        freg->set(F_PREDPC, predPC);

    setDInput(dreg, stat, icode, ifun, rA, rB, valC, valP);
    calculateControlSignals(pipeRegs);
    return false;
}

/* doClockHigh
 *
 * applies the appropriate control signal to the F
 * and D register instances
 *
 * @param: pipeRegs - array of the pipeline register (F, D, E, M, W instances)
 */
void FetchStage::doClockHigh(PipeRegArray* pipeRegs) {
    PipeReg* freg = pipeRegs->getFetchReg();
    PipeReg* dreg = pipeRegs->getDecodeReg();

    if (!F_stall) {
        freg->normal();
    }

    if (D_bubble) {
        ((D *)dreg)->bubble();
    } else if (!D_stall) {
        dreg->normal();
    }
}

/* setDInput
 * provides the input to potentially be stored in the D register
 * during doClockHigh
 *
 * @param: dreg - pointer to the D register instance
 * @param: stat - value to be stored in the stat pipeline register within D
 * @param: icode - value to be stored in the icode pipeline register within D
 * @param: ifun - value to be stored in the ifun pipeline register within D
 * @param: rA - value to be stored in the rA pipeline register within D
 * @param: rB - value to be stored in the rB pipeline register within D
 * @param: valC - value to be stored in the valC pipeline register within D
 * @param: valP - value to be stored in the valP pipeline register within D
 */
void FetchStage::setDInput(PipeReg* dreg, uint64_t stat, uint64_t icode,
                           uint64_t ifun, uint64_t rA, uint64_t rB,
                           uint64_t valC, uint64_t valP) {
    dreg->set(D_STAT, stat);
    dreg->set(D_ICODE, icode);
    dreg->set(D_IFUN, ifun);
    dreg->set(D_RA, rA);
    dreg->set(D_RB, rB);
    dreg->set(D_VALC, valC);
    dreg->set(D_VALP, valP);
}

/*
 * Selects the next PC based on branch mispredictions,
 * return instructions, or the predicted PC.
 */
uint64_t FetchStage::selectPC(PipeRegArray* pipeRegs) {
    PipeReg* freg = pipeRegs->getFetchReg();
    PipeReg* mreg = pipeRegs->getMemoryReg();
    PipeReg* wreg = pipeRegs->getWritebackReg();

    if (mreg->get(M_ICODE) == Instruction::IJXX &&
        !mreg->get(M_CND)) {
        return mreg->get(M_VALA);
    }

    if (wreg->get(W_ICODE) == Instruction::IRET) {
        return wreg->get(W_VALM);
    }

    return freg->get(F_PREDPC);
}

/*
 * Reads the register byte when required and extracts
 * the source and destination register IDs.
 * Reports invalid memory accesses through mem_error.
 */
void FetchStage::getRegIds(bool needregId, uint64_t f_pc,
                           uint64_t& rA, uint64_t& rB,
                           bool& mem_error) {
    if (needregId) {
        uint64_t regByte = mem->getByte(f_pc + 1, mem_error);
        rA = Tools::getBits(regByte, 4, 7);
        rB = Tools::getBits(regByte, 0, 3);
    }
}

/*
 * Returns true if the instruction contains a register byte.
 */
bool FetchStage::needRegIds(uint64_t icode) {
    return icode == Instruction::IRRMOVQ ||
           icode == Instruction::IOPQ ||
           icode == Instruction::IPUSHQ ||
           icode == Instruction::IPOPQ ||
           icode == Instruction::IIRMOVQ ||
           icode == Instruction::IRMMOVQ ||
           icode == Instruction::IMRMOVQ ||
           icode == Instruction::IADDQ;
}

/*
 * Returns true if the instruction contains an immediate value.
 */
bool FetchStage::needValC(uint64_t icode) {
    return icode == Instruction::IIRMOVQ ||
           icode == Instruction::IRMMOVQ ||
           icode == Instruction::IMRMOVQ ||
           icode == Instruction::IJXX ||
           icode == Instruction::ICALL ||
           icode == Instruction::IADDQ;
}

/*
 * Reads the eight-byte immediate value from memory
 * when required by the instruction.
 */
uint64_t FetchStage::getValC(bool needvalC, bool needregId,
                             uint64_t f_pc, bool& mem_error) {
    if (needvalC) {
        uint8_t memBytes[LONGSIZE];
        uint64_t addr = f_pc + (needregId ? 2 : 1);

        for (int i = 0; i < LONGSIZE; i++) {
            memBytes[i] = mem->getByte(addr, mem_error);
            addr++;
        }

        return Tools::buildLong(memBytes);
    }

    return 0;
}

/*
 * Predicts the next PC using the target address for jumps
 * and calls, or the next sequential address otherwise.
 */
uint64_t FetchStage::predictPC(uint64_t icode, uint64_t valC, uint64_t valP) {
    if (icode == Instruction::IJXX || icode == Instruction::ICALL) {
        return valC;
    }

    return valP;
}

/*
 * Calculates the next sequential PC using the instruction's
 * length, including any register byte and immediate value.
 */
uint64_t FetchStage::PCincrement(uint64_t f_pc, bool needRegIds,
                                 bool needValC) {
    uint64_t valP = f_pc + 1;

    if (needRegIds) {
        valP += 1;
    }

    if (needValC) {
        valP += LONGSIZE;
    }

    return valP;
}

/*
 * Checks whether the instruction code is supported
 * by the simulator.
 */
bool FetchStage::instrValid(uint64_t icode) {
    switch (icode)
    {
        case Instruction::INOP:
        case Instruction::IHALT:
        case Instruction::IRRMOVQ:
        case Instruction::IIRMOVQ:
        case Instruction::IRMMOVQ:
        case Instruction::IMRMOVQ:
        case Instruction::IOPQ:
        case Instruction::IJXX:
        case Instruction::ICALL:
        case Instruction::IRET:
        case Instruction::IPUSHQ:
        case Instruction::IPOPQ:
        case Instruction::IADDQ:
            return true;
        default:
            return false;
            
    }
}

/*
 * Determines the instruction status based on memory errors,
 * invalid instruction codes, and halt instructions.
 */
uint64_t FetchStage::fStat(bool mem_error, bool instr_valid,
                           uint64_t icode) {
    if (mem_error) {
        return Status::SADR;
    }

    if (!instr_valid) {
        return Status::SINS;
    }

    if (icode == Instruction::IHALT) {
        return Status::SHLT;
    }

    return Status::SAOK;
}

/*
 * Determines whether the Fetch register must stall due
 * to a load/use hazard or a pending return instruction.
 */
bool FetchStage::calculateFStall(PipeRegArray* pipeRegs) {
    PipeReg* dreg = pipeRegs->getDecodeReg();
    PipeReg* ereg = pipeRegs->getExecuteReg();
    PipeReg* mreg = pipeRegs->getMemoryReg();

    uint64_t D_icode = dreg->get(D_ICODE);
    uint64_t E_icode = ereg->get(E_ICODE);
    uint64_t M_icode = mreg->get(M_ICODE);

    bool loadUse = calculateDStall(pipeRegs);

    bool retInPipeline = D_icode == Instruction::IRET ||
                         E_icode == Instruction::IRET ||
                         M_icode == Instruction::IRET;

    return loadUse || retInPipeline;
}

/*
 * Determines whether the Decode register must stall
 * due to a load/use hazard.
 */
bool FetchStage::calculateDStall(PipeRegArray* pipeRegs) {
    PipeReg* ereg = pipeRegs->getExecuteReg();

    uint64_t E_icode = ereg->get(E_ICODE);
    uint64_t E_dstM = ereg->get(E_DSTM);

    return (E_icode == Instruction::IMRMOVQ ||
            E_icode == Instruction::IPOPQ) &&
           (E_dstM == Stage::d_srcA ||
            E_dstM == Stage::d_srcB);
}

/*
 * Updates the Fetch and Decode stall and bubble signals
 * for the current clock cycle.
 */
void FetchStage::calculateControlSignals(PipeRegArray* pipeRegs) {
    F_stall = calculateFStall(pipeRegs);
    D_stall = calculateDStall(pipeRegs);
    D_bubble = calculateDBubble(pipeRegs);
}

/*
 * Determines whether the Decode register must bubble
 * due to a mispredicted branch or a return instruction
 * without a load/use hazard.
 */
bool FetchStage::calculateDBubble(PipeRegArray* pipeRegs) {
    PipeReg* dreg = pipeRegs->getDecodeReg();
    PipeReg* ereg = pipeRegs->getExecuteReg();
    PipeReg* mreg = pipeRegs->getMemoryReg();

    uint64_t D_icode = dreg->get(D_ICODE);
    uint64_t E_icode = ereg->get(E_ICODE);
    uint64_t M_icode = mreg->get(M_ICODE);

    bool mispredictedBranch = E_icode == Instruction::IJXX &&
                              !Stage::e_Cnd;

    bool loadUse = calculateDStall(pipeRegs);

    bool retInPipeline = D_icode == Instruction::IRET ||
                         E_icode == Instruction::IRET ||
                         M_icode == Instruction::IRET;

    return mispredictedBranch || (!loadUse && retInPipeline);
}