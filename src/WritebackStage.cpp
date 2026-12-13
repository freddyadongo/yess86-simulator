#include "PipeRegArray.h"
#include "WritebackStage.h"
#include "W.h"
#include "Status.h"
#include "RegisterFile.h"

/*
 * doClockLow
 *
 * Performs the Writeback stage combinational logic that is performed when
 * the clock edge is low.
 *
 * @param: pipeRegs - array of the pipeline register
                      (F, D, E, M, W instances)
 */
bool WritebackStage::doClockLow(PipeRegArray* pipeRegs) {
    PipeReg* wreg = pipeRegs->getWritebackReg();

    uint64_t stat = wreg->get(W_STAT);

    if (stat != Status::SAOK) {
        return true;
    }

    return false;
}

/* doClockHigh
 *
 * It writes the ALU results during the doClockHigh
 *
 * @param: pipeRegs - array of the pipeline register (F, D, E, M, W instances)
 */
void WritebackStage::doClockHigh(PipeRegArray* pipeRegs) {
    PipeReg* wreg = pipeRegs->getWritebackReg();

    uint64_t valE = wreg->get(W_VALE);
    uint64_t dstE = wreg->get(W_DSTE);

    uint64_t valM = wreg->get(W_VALM);
    uint64_t dstM = wreg->get(W_DSTM);

    bool error = false;
    RegisterFile* reg = RegisterFile::getInstance();

    reg->writeRegister(valE, dstE, error);
    reg->writeRegister(valM, dstM, error);
}
