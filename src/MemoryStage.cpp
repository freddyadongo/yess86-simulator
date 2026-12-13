#include "MemoryStage.h"
#include "PipeRegArray.h"
#include "PipeReg.h"
#include "M.h"
#include "W.h"
#include "Instruction.h"
#include "Status.h"


/*
 * Performs the Memory stage operations during the low clock.
 * Reads or writes memory, checks for memory errors, and
 * prepares the inputs for the Writeback register.
 */
bool MemoryStage::doClockLow(PipeRegArray* pipeRegs) {
    PipeReg* mreg = pipeRegs->getMemoryReg();
    PipeReg* wreg = pipeRegs->getWritebackReg();

    uint64_t M_stat = mreg->get(M_STAT);
    uint64_t icode = mreg->get(M_ICODE);
    uint64_t valE = mreg->get(M_VALE);
    uint64_t valA = mreg->get(M_VALA);
    uint64_t dstE = mreg->get(M_DSTE);
    uint64_t dstM = mreg->get(M_DSTM);

    uint64_t address = memAddr(icode, valE, valA);
    bool mem_error = false;

    m_valM = 0;

    if (memRead(icode)) {
        m_valM = mem->getLong(address, mem_error);
    }

    if (memWrite(icode)) {
        mem->putLong(valA, address, mem_error);
    }

    if (mem_error) {
    Stage::m_stat = Status::SADR;
    } else {
    Stage::m_stat = M_stat;
    }

    setWInput(wreg, Stage::m_stat, icode, valE, m_valM, dstE, dstM);

    return false;
}

/* doClockHigh
 *
 * applies the appropriate control signal to the W register instance
 *
 * @param: pipeRegs - array of the pipeline register (F, D, E, M, W instances)
 */
void MemoryStage::doClockHigh(PipeRegArray* pipeRegs) {
    PipeReg* wreg = pipeRegs->getWritebackReg();
    wreg->normal();
}


/*
 * Sets the input values for the Writeback pipeline register,
 * including the instruction status, results, and destinations.
 */
void MemoryStage::setWInput(PipeReg* wreg, uint64_t stat, uint64_t icode,
                           uint64_t valE, uint64_t valM, uint64_t dstE,
                           uint64_t dstM) {
    wreg->set(W_STAT, stat);
    wreg->set(W_ICODE, icode);
    wreg->set(W_VALE, valE);
    wreg->set(W_VALM, valM);
    wreg->set(W_DSTE, dstE);
    wreg->set(W_DSTM, dstM);
}

/*
 * Determines the memory address using valE or valA,
 * depending on the instruction being executed.
 */
uint64_t MemoryStage::memAddr(uint64_t icode, uint64_t valE,
                            uint64_t valA) {
if (icode == Instruction::IRMMOVQ || icode == Instruction::IPUSHQ ||
    icode == Instruction::ICALL || icode == Instruction::IMRMOVQ) {
    return valE;
}

if (icode == Instruction::IPOPQ || icode == Instruction::IRET) {
    return valA;
}

    return 0;
}

/*
 * Returns true if the instruction requires reading
 * a value from memory.
 */
bool MemoryStage::memRead(uint64_t icode) {
    return icode == Instruction::IMRMOVQ ||
           icode == Instruction::IPOPQ ||
           icode == Instruction::IRET;
}

/*
 * Returns true if the instruction requires writing
 * a value to memory.
 */
bool MemoryStage::memWrite(uint64_t icode) {
    return icode == Instruction::IRMMOVQ ||
           icode == Instruction::IPUSHQ ||
           icode == Instruction::ICALL;
}