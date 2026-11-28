#ifndef clox_value_h
#define clox_value_h

#include "common.h"

typedef struct Obj Obj;
typedef struct ObjString ObjString;

#define SHORT_STRING_MAX 8 // 8 bytes, larger, character could be stored inline

typedef enum {
  VAL_BOOL,
  VAL_NIL,
  VAL_NUMBER,
  VAL_OBJ,
  VAL_SHORT_STRING,
} ValueType;

typedef struct {
  ValueType type;
  uint8_t slen;
  union {
    bool boolean;
    double number;
    Obj* obj; 
    char chars[SHORT_STRING_MAX];
  } as; 
} Value;

typedef struct {
  int capacity;
  int count;
  Value* values;
} ValueArray;

bool valuesEqual(Value a, Value b);

#define AS_BOOL(value)    ((value).as.boolean)
#define AS_NUMBER(value)  ((value).as.number)
#define AS_OBJ(value)     ((value).as.obj) 

#define BOOL_VAL(value)   ((Value){.type = VAL_BOOL,   .as = {.boolean = (value)}})
#define NIL_VAL           ((Value){.type = VAL_NIL,    .as = {.number = 0}})
#define NUMBER_VAL(value) ((Value){.type = VAL_NUMBER, .as = {.number = (value)}})
#define OBJ_VAL(object)   ((Value){.type = VAL_OBJ,    .as = {.obj = (Obj*)(object)}})

#define IS_BOOL(value)    ((value).type == VAL_BOOL)
#define IS_NIL(value)     ((value).type == VAL_NIL)
#define IS_NUMBER(value) ((value).type == VAL_NUMBER)
#define IS_OBJ(value)     ((value).type == VAL_OBJ)

#define IS_SHORT_STRING(value) ((value).type == VAL_SHORT_STRING)
#define IS_STRING_VAL(value) (IS_SHORT_STRING(value) || IS_STRING(value))

void initValueArray(ValueArray* array);
void writeValueArray(ValueArray* array, Value value);
void freeValueArray(ValueArray* array);
void printValue(Value value);

#endif

