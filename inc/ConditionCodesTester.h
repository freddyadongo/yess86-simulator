#ifndef CONDITIONCODESTESTER_H
#define CONDITIONCODESTESTER_H

// class to test the ConditionCodes class
class ConditionCodesTester {
   private:
    ConditionCodes* cc;

   public:
    ConditionCodesTester();
    void doConditionCodesTests();
    void doSetClearConditionCodeTests(int32_t ccNum, int32_t ccNumEx1,
                                      int32_t ccNumEx2);
    void doErrorConditionCodeTests(int32_t ccNum);
};
#endif
