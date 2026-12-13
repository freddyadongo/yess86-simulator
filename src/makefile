#src makefile
#Compiles .cpp files in src directory

CC = g++
INC = ../inc
BIN = ../bin
SRC = ../src
OBJD = ../obj
CFLAGS = -g -c -Wall -std=c++23 -I $(INC)

#Header files included by any .C file in this directory
_DEPS = Memory.h RegisterFile.h ConditionCodes.h Tools.h Loader.h String.h \
		DecodeStage.h ExecuteStage.h Instruction.h MemoryStage.h PipeRegArray.h \
		Stage.h D.h FetchStage.h PipeRegField.h Status.h W.h CPU.h E.h F.h M.h \
		PipeReg.h StageArray.h WritebackStage.h

#Define DEPS macro which is the same as _DEPS with the INC path in front
# of each .h file name
DEPS = $(patsubst %,$(INC)/%,$(_DEPS))

#Object files for each .C file in this directory
_OBJ =  Memory.o RegisterFile.o ConditionCodes.o Tools.o Loader.o String.o yess.o \
		DecodeStage.o ExecuteStage.o MemoryStage.o PipeRegArray.o \
		Stage.o D.o FetchStage.o PipeRegField.o W.o CPU.o E.o F.o M.o \
		PipeReg.o StageArray.o WritebackStage.o 

#Define OBJ macro which is the same as _OBJ with the OBJD path in front
# of each .C file name
OBJ = $(patsubst %,$(OBJD)/%,$(_OBJ))

#Suffix rule. Each .cpp is dependent upon all .h files
# listed in the macro DEPS
#First command creates OBJD directory if one doesn't exist
#Second command creates .o out of .cpp file
$(OBJD)/%.o: %.cpp $(DEPS)
	@mkdir -p $(OBJD)
	$(CC) $(CFLAGS) $< -o $@

$(BIN)/yess: $(OBJ)
	$(CC) $(OBJ) -o $(BIN)/yess

#all target causes .cpp files do be compiled if needed
all: $(OBJ)

#phony target doesn't correspond to a file
.PHONY: clean
clean:
	rm -f $(OBJ) $(BIN)/yess
