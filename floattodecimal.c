#include <stdint.h>
#include <stdio.h>
#include <immintrin.h>

#define OVER 1
#define UNDER 2
#define DIV_ON_ZERO 3
#define TRUE 1
#define FALSE 0
#define ERROR 4
#define NUMBER_TO_BIG (1U << 30)
#define FLAG_CARRY 29
#define SIZE_DECIMAL 3  // size mantissa
#define SIZE_BUF192 6   // size mantissa

#define OK 0

typedef struct {
  unsigned int data;
  unsigned int ieee[3];
} s21_decimal;

typedef struct {
  unsigned int ieee[6];
  unsigned int remainder;
  unsigned int bitRemainder;
  int data;
} buf192;

union bit {
  float fl;
  int bit;
};

int s21_add(s21_decimal* valueOne, s21_decimal* valueRemd, s21_decimal* result); //done
int s21_sub(s21_decimal* valueOne, s21_decimal* valueRemd, s21_decimal* result);
int s21_mul(s21_decimal* valueOne, s21_decimal* valueRemd, s21_decimal* result); //done
int s21_div(s21_decimal* valueOne, s21_decimal* valueRemd, s21_decimal* result);

int s21_is_less(s21_decimal* valueOne, s21_decimal* valueTwo); //done
int s21_is_less_or_equal(s21_decimal* valueOne, s21_decimal* valueTwo);
int s21_is_greater(s21_decimal* valueOne, s21_decimal* valueTwo);
int s21_is_greater_or_equal(s21_decimal* valueOne, s21_decimal* valueTwo);
int s21_is_equal(s21_decimal* valueOne, s21_decimal* valueTwo);
int s21_is_not_equal(s21_decimal* valueOne, s21_decimal* valueTwo);

int s21_floor(s21_decimal value, s21_decimal* result);
int s21_round(s21_decimal value, s21_decimal* result);
int s21_truncate(s21_decimal value, s21_decimal* result);
int s21_negate(s21_decimal value, s21_decimal* result);

int s21_from_int_to_decimal(int src, s21_decimal* dst);
int s21_from_float_to_decimal(float src, s21_decimal* dst);  // done
int s21_from_decimal_to_int(s21_decimal* src, int* dst);
int s21_from_decimal_to_float(s21_decimal* src, float* dst); //done

buf192 get_degree_10(int* index) {
  buf192 degree_10[29] = {
      {1, 0, 0, 0, 0, 0},
      {10, 0, 0, 0, 0, 0},
      {100, 0, 0, 0, 0, 0},
      {1000, 0, 0, 0, 0, 0},
      {10000, 0, 0, 0, 0, 0},
      {100000, 0, 0, 0, 0, 0},
      {1000000, 0, 0, 0, 0, 0},
      {10000000, 0, 0, 0, 0, 0},
      {100000000, 0, 0, 0, 0, 0},
      {1000000000, 0, 0, 0, 0, 0},
      {1410065408, 2, 0, 0, 0, 0},
      {1215752192, 23, 0, 0, 0, 0},
      {3567587328, 232, 0, 0, 0, 0},
      {1316134912, 2328, 0, 0, 0, 0},
      {276447232, 23283, 0, 0, 0, 0},
      {2764472320, 232830, 0, 0, 0, 0},
      {1874919424, 2328306, 0, 0, 0, 0},
      {1569325056, 23283064, 0, 0, 0, 0},
      {2808348672, 232830643, 0, 0, 0, 0},
      {2313682944, 2328306436, 0, 0, 0, 0},
      {1661992960, 1808227885, 5, 0, 0, 0},
      {3735027712, 902409669, 54, 0, 0, 0},
      {2990538752, 434162106, 542, 0, 0, 0},
      {4135583744, 46653770, 5421, 0, 0, 0},
      {2701131776, 466537709, 54210, 0, 0, 0},
      {1241513984, 370409800, 542101, 0, 0, 0},
      {3825205248, 3704098002, 5421010, 0, 0, 0},
      {3892314112, 2681241660, 54210108, 0, 0, 0},
      {268435456, 1042612833, 542101086, 0, 0, 0},
  };
  *index = (*index >= 0) ? *index : 0;
  *index = (*index <= 28) ? *index : 28;
  return degree_10[*index];
}

buf192 get_negative_degree_10(int index) {
  buf192 degree_10[29] = {
{0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0, 0},
{0x9999999aU, 0x99999999U, 0x99999999U, 0x19999999U, 0, 0},
{0x5c28f5c3U, 0x28f5c28fU, 0xf5c28f5cU, 0x028f5c28U, 0, 0},
{0x56041893U, 0x9db22d0eU, 0x4bc6a7efU, 0x00418937U, 0, 0},
{0x089a0275U, 0x295e9e1bU, 0xbac710cbU, 0x00068db8U, 0, 0},
{0x80dc3372U, 0x84230fcfU, 0xac471b47U, 0x0000a7c5U, 0, 0},
{0xf3493858U, 0x8d36b4c7U, 0xf7a0b5edU, 0x000010c6U, 0, 0},
{0x6520ec09U, 0xf485787aU, 0x7f29abcaU, 0x000001adU, 0, 0},
{0x70834aceU, 0x1873bf3fU, 0xf31dc461U, 0x0000002aU, 0, 0},
{0x8b405448U, 0xb5a52cb9U, 0x4b82fa09U, 0x00000004U, 0, 0},
{0x5ab9a207U, 0x5ef6eadfU, 0x6df37f67U, 0x00000000U, 0, 0},
{0xef78f69aU, 0xbcb24aafU, 0x0afebff0U, 0x00000000U, 0, 0},
{0x97f27f0fU, 0x12dea111U, 0x01197998U, 0x00000000U, 0, 0},
{0xc2650cb5U, 0x68497681U, 0x001c25c2U, 0x00000000U, 0, 0},
{0x603d4e12U, 0x70d42573U, 0x0002d093U, 0x00000000U, 0, 0},
{0x566c87cfU, 0xbe7b9d58U, 0x0000480eU, 0x00000000U, 0, 0},
{0x6f0ada61U, 0xaca5f622U, 0x00000734U, 0x00000000U, 0, 0},
{0xa4b4490aU, 0x77aa3236U, 0x000000b8U, 0x00000000U, 0, 0},
{0x43aba0e7U, 0x725dd1d2U, 0x00000012U, 0x00000000U, 0, 0},
{0x6d2ac34aU, 0xd83c94fbU, 0x00000001U, 0x00000000U, 0, 0},
{0x248446bbU, 0x2f394219U, 0x00000000U, 0x00000000U, 0, 0},
{0x83a6d3dfU, 0x04b8ed02U, 0x00000000U, 0x00000000U, 0, 0},
{0x405d7b96U, 0x0078e480U, 0x00000000U, 0x00000000U, 0, 0},
{0xa0095929U, 0x000c16d9U, 0x00000000U, 0x00000000U, 0, 0},
{0x299a88eaU, 0x0001357cU, 0x00000000U, 0x00000000U, 0, 0},
{0xd0f5da7eU, 0x00001ef2U, 0x00000000U, 0x00000000U, 0, 0},
{0x481895d9U, 0x00000318U, 0x00000000U, 0x00000000U, 0, 0},
{0x3a68dbc9U, 0x0000004fU, 0x00000000U, 0x00000000U, 0, 0},
{0xec3daf94U, 0x00000007U, 0x00000000U, 0x00000000U, 0, 0}
};
  index = (index >= 0) ? index : 0;
  index = (index <= 28) ? index : 28;
  return degree_10[index];
}

int main() {
  float f = 3.14159;
  s21_decimal d = {1<<31, 5, 0, 0};
  s21_decimal a = {0, 5, 0, 0};
  s21_decimal r = {0};
  int res = s21_is_less(&a, &d);
  printf("%u\n", res);
  printf("%u %x %x %x\n", (r.data >> 16) & 255, r.ieee[2], r.ieee[1], r.ieee[0]);
  printf("%d %u %u %u\n", r.data >> 31, r.ieee[2], r.ieee[1], r.ieee[0]);
  res = s21_mul(&d, &a, &r);
  printf("%u\n", res);
  printf("%u %x %x %x\n", (r.data >> 16) & 255, r.ieee[2], r.ieee[1], r.ieee[0]);
  printf("%d %u %u %u\n", r.data >> 31, r.ieee[2], r.ieee[1], r.ieee[0]);
  res = s21_from_float_to_decimal(f, &r);
  printf("%u %f\n", res, f);
  printf("%u %x %x %x\n", (r.data >> 16) & 255, r.ieee[2], r.ieee[1], r.ieee[0]);
  printf("%d %u %u %u\n", r.data >> 31, r.ieee[2], r.ieee[1], r.ieee[0]);
  res = s21_from_decimal_to_float(&r, &f);
  printf("%u %f\n", res, f);
  printf("%u %x %x %x\n", (r.data >> 16) & 255, r.ieee[2], r.ieee[1], r.ieee[0]);
  printf("%d %u %u %u\n", r.data >> 31, r.ieee[2], r.ieee[1], r.ieee[0]);
    res = s21_add(&d, &a, &r);
  printf("%u\n", res);
  printf("%u %x %x %x\n", (r.data >> 16) & 255, r.ieee[2], r.ieee[1], r.ieee[0]);
  printf("%d %u %u %u\n", r.data >> 31, r.ieee[2], r.ieee[1], r.ieee[0]);
} 

int convert_buf_to_decimal(buf192* src, s21_decimal* dst) {

  for (int i = 0; i < SIZE_DECIMAL; i++) {
    dst->ieee[i] = src->ieee[i];
  }
  dst->data |= (src->data & 0xFF) << 16;

  return OK;
}

int convert_decimal_to_buf(s21_decimal* src, buf192* dst) {

  for (int i = 0; i < SIZE_DECIMAL; i++) {
    dst->ieee[i] = src->ieee[i];
  }
  dst->data |= (src->data & 0x7F0000) >> 16;
  dst->data |= (src->data & 0x80000000);

  return OK;
}

int  increment(buf192* value){ 
  unsigned long long buf = 1;
  for(int i = 0; i < SIZE_BUF192; i++) {
    buf += value->ieee[i];
    value->ieee[i] = buf & 0xFFFFFFFF;
    buf = buf >> 32;
  }

  return OK;
}

int  increment_256(unsigned int value[8], int mask){
  if(mask == 0) return OK;

  unsigned long long buf = 1 & mask;
  for(int i = 0; i < 8; i++) {
    buf += value[i];
    value[i] = buf & 0xFFFFFFFF;
    buf = buf >> 32;
  }

  return OK;
}

int invert_number(buf192* value) {
  
  for(int i = 0; i < SIZE_BUF192; i++) {
    value->ieee[i] = ~(value->ieee[i]);
  }

  return OK;
}

int extraction_data_from_fl(float src, unsigned int* mantissa,
                            unsigned int* exponent) {
  union bit bitFL;
  bitFL.fl = src;

  *mantissa = (bitFL.bit & 0x7FFFFF) + 0x800000;
  *exponent = bitFL.bit >> 23;

  return OK;
}

int mult_10_decimal(buf192* value) {

  unsigned long long buf = 0;
  unsigned long long remainder = 0;
  for (int i = 0; i < SIZE_BUF192; i++) {
    buf = value->ieee[i];
    buf = ((buf << 3) + (buf << 1)) + remainder;
    value->ieee[i] = buf & 0xFFFFFFFF;
    remainder = buf >> 32;
  }
  value->data++;
  return OK;
}

int div_10_decimal(buf192* value) {

  unsigned long long buf = 0;
  unsigned long long rem = 0;
  for (int i = SIZE_BUF192 - 1; i >= 0; i--) {
    buf = value->ieee[i] + (rem << 32);
    value->ieee[i] = buf / 10;
    rem = buf % 10;
  }
  value->remainder = rem;
  value->data--;

  return OK;
}

int div_10_256(unsigned int value[8], unsigned int* data) {
  
  unsigned long long buf = 0;
  unsigned long long remd = 0;
  for (int i = 7; i >= 0; i--) {
    buf = ( (remd << 32) | value[i]);
    value[i] = buf / 10;
    remd = buf % 10;
  }
  *data = (*data) - (1 << 16);

  if (remd > 5 || ((value[0] & 1) && remd >= 5)) {
    increment_256(value, 1);
    remd = 0;
  }

  return OK;
}

int mult_mantissa_on_targ_degree(buf192* value, unsigned int mantissa) {

  unsigned long long buf = 0;
  unsigned long long remainder = 0;

  for (int i = 0; i < SIZE_BUF192; i++) {
    buf = value->ieee[i];
    buf = (buf * mantissa) + remainder;
    value->ieee[i] = buf & 0xFFFFFFFF;
    remainder = buf >> 32;
  }

  return OK;
}

int shift_left(buf192* rawMantissa, int sizeShift) {

  unsigned int countBits = sizeShift % 32,
               shiftRemainder = (countBits ? 32 : 0) - countBits,
               ranks = sizeShift / 32;

  for (int i = SIZE_BUF192 - 1, j = i - ranks; ranks && i >= 0; i--, j--) {
    rawMantissa->ieee[i] = (j >= 0) ? rawMantissa->ieee[j] : 0;
  }

  for (int i = SIZE_BUF192 - 1; countBits && i > 0; i--) {
    rawMantissa->ieee[i] = (rawMantissa->ieee[i] << countBits) |
                           (rawMantissa->ieee[i - 1] >> shiftRemainder);
  }
  rawMantissa->ieee[0] = rawMantissa->ieee[0] << countBits;

  return OK;
}

int shift_right(buf192* rawMantissa, int sizeShift) {

  unsigned int countBits = sizeShift % 32,
               shiftRemainder = (countBits ? 32 : 0) - countBits,
               ranks = sizeShift / 32;

  for (int i = 0, j = i + ranks; ranks && i < SIZE_BUF192; i++, j++) {
    rawMantissa->ieee[i] = (j < SIZE_BUF192) ? rawMantissa->ieee[j] : 0;
  }

  rawMantissa->bitRemainder = rawMantissa->ieee[0] << countBits;
  for (int i = 0; countBits && i < SIZE_BUF192 - 1; i++) {
    rawMantissa->ieee[i] = (rawMantissa->ieee[i] >> countBits) |
                           (rawMantissa->ieee[i + 1] << shiftRemainder);
  }
  rawMantissa->ieee[SIZE_BUF192 - 1] =
      (rawMantissa->ieee[SIZE_BUF192 - 1] >> countBits);

  return OK;
 }

int size(buf192* src) {

  for (int i = 1; i < SIZE_BUF192; i++) {
    if (src->ieee[i]) src->data |= 256;
  }

  if (!(src->data & (NUMBER_TO_BIG)) && src->ieee[0] > 10000000) src->data |= 256;

  return OK;
}

int bank_round(buf192* value) {

  if ((value->ieee[0] & 1) && (value->bitRemainder & 0x80000000)) {
    increment(value);
    value->bitRemainder = 0;
  }

  if ((value->ieee[0] & 1) && value->remainder >= 5) {
    increment(value);
    value->remainder = 0;
  }

  return OK;
}

int truncate_zero(buf192* value) {

  for (int i = 0; value->data && ((value->ieee[0] % 10) == 0); i++) {
    div_10_decimal(value);
  }

  return OK;
}

int normalization(buf192* src, s21_decimal* dst) {

  size(src);
  int mustDiv = src->data & 256;
  if (mustDiv) src->data -= 256;

  for (; mustDiv && !(src->ieee[0] < 10000000);) {
    div_10_decimal(src);
  }
  bank_round(src);

  for (; src->data < 0 || src->ieee[0] < 1000000;) {
    mult_10_decimal(src);
  }
  truncate_zero(src);

  int result = OK;
  if (src->ieee[3] || (src->data < 0) || (src->data & 0x20000000)) result = OVER;
  if (src->data > 28) result = UNDER;
  if (result == OK) {
    convert_buf_to_decimal(src, dst);
  }

  return result;
}

int normalization256(unsigned int src[8], s21_decimal* dst) {
  int remd = src[0] % 10;
  while((!remd && (dst->data & 0x007F0000)) || (src[3] && (dst->data & 0x007F0000))) {
  div_10_256(src, &(dst->data));
  remd = src[0] % 10;
  }

  if (src[3] || src[4] ||  src[5] || src[6] || src[7]) return OVER;
  for(int i = 0; i < SIZE_DECIMAL; i++){
    dst->ieee[i] = src[i];
  }

  return OK;
}

int decimal_is_zero(s21_decimal *value){
  return !(value->ieee[0] || value->ieee[1] || value->ieee[2]);
}

int mult_on_negativ_deggree(buf192* buffer, s21_decimal* value) {

  unsigned long long buf = 0;
  unsigned long long carry = 0;
  unsigned long long carrySUM = 0;
  unsigned int tmpBuf[8] = {0};

  buf =
      (unsigned long long)value->ieee[0] * (unsigned long long)buffer->ieee[0];
  carry = buf >> 32;
  tmpBuf[0] = buf & 0xFFFFFFFF;

  buf =
      (unsigned long long)value->ieee[0] * (unsigned long long)buffer->ieee[1];
  carrySUM = carry + (buf & 0xFFFFFFFF);
  carry = carry >> 32;
  carry = carry + (buf >> 32) + (carrySUM >> 32);
  buf =
      (unsigned long long)value->ieee[1] * (unsigned long long)buffer->ieee[0];
  carrySUM = carrySUM + (buf & 0xFFFFFFFF);
  carry = carry + (buf >> 32) + (carrySUM >> 32);
  tmpBuf[1] = carrySUM & 0xFFFFFFFF;

  buf =
      (unsigned long long)value->ieee[0] * (unsigned long long)buffer->ieee[2];
  carrySUM = carry + (buf & 0xFFFFFFFF);
  carry = carry >> 32;
  carry = carry + (buf >> 32) + (carrySUM >> 32);
  buf =
      (unsigned long long)value->ieee[1] * (unsigned long long)buffer->ieee[1];
  carrySUM = carrySUM + (buf & 0xFFFFFFFF);
  carry = carry + (buf >> 32) + (carrySUM >> 32);
  buf =
      (unsigned long long)value->ieee[2] * (unsigned long long)buffer->ieee[0];
  carrySUM = carrySUM + (buf & 0xFFFFFFFF);
  carry = carry + (buf >> 32) + (carrySUM >> 32);
  tmpBuf[2] = carrySUM & 0xFFFFFFFF;

  buf =
      (unsigned long long)value->ieee[0] * (unsigned long long)buffer->ieee[3];
  carrySUM = carry + (buf & 0xFFFFFFFF);
  carry = carry >> 32;
  carry = carry + (buf >> 32) + (carrySUM >> 32);
  buf =
      (unsigned long long)value->ieee[1] * (unsigned long long)buffer->ieee[2];
  carrySUM = carrySUM + (buf & 0xFFFFFFFF);
  carry = carry + (buf >> 32) + (carrySUM >> 32);
  buf =
      (unsigned long long)value->ieee[2] * (unsigned long long)buffer->ieee[1];
  carrySUM = carrySUM + (buf & 0xFFFFFFFF);
  carry = carry + (buf >> 32) + (carrySUM >> 32);
  tmpBuf[3] = carrySUM & 0xFFFFFFFF;

  buf =
      (unsigned long long)value->ieee[1] * (unsigned long long)buffer->ieee[3];
  carrySUM = carry + (buf & 0xFFFFFFFF);
  carry = carry >> 32;
  carry = carry + (buf >> 32) + (carrySUM >> 32);
  buf =
      (unsigned long long)value->ieee[2] * (unsigned long long)buffer->ieee[2];
  carrySUM = carrySUM + (buf & 0xFFFFFFFF);
  carry = carry + (buf >> 32) + (carrySUM >> 32);
  tmpBuf[4] = carrySUM & 0xFFFFFFFF;

  buf =
      (unsigned long long)value->ieee[2] * (unsigned long long)buffer->ieee[3];
  carrySUM = carry + (buf & 0xFFFFFFFF);
  carry = carry >> 32;
  carry = carry + (buf >> 32) + (carrySUM >> 32);
  tmpBuf[5] = carrySUM & 0xFFFFFFFF;

  tmpBuf[6] = carry >> 32;

  for (int i = 0; i < SIZE_BUF192; i++) {
    buffer->ieee[5 - i] = tmpBuf[6 - i];
  }

  return OK;
}

unsigned int normalization_mantiss(buf192* value, unsigned long long* mantissaRAW, int* indexMSB) {

  int countZERO = __builtin_clz(*mantissaRAW >> 32);
  int shift = (64 - countZERO) - 24;
  *indexMSB += (32 - (countZERO + 1)) ;
  unsigned int mantissa = *mantissaRAW >> shift;
  unsigned int bitRemainder = (unsigned long long)(*mantissaRAW << (countZERO + 24)) >> 32;
  int plusONE = ((bitRemainder & 0x80000000) && (bitRemainder & 0x7FFFFFFF)) ||
                ((mantissa & 1) && (bitRemainder & 0x80000000));
  mantissa += plusONE;

  return mantissa;
}

unsigned int get_mantissa(buf192* value, int* indexMSB){

  int countZERO = 0;
  int numberDIG = 0;
  for(int i = SIZE_BUF192; !numberDIG; i--){
    numberDIG = i & -(value->ieee[i - 1] != 0);
    *indexMSB -=32;
  }

  unsigned int low = (value->ieee[numberDIG - 2] & -((numberDIG - 1) > 0));
  unsigned long long rawMantissa = ((unsigned long long)value->ieee[numberDIG - 1] << 32) | low;
  unsigned int mantissa = normalization_mantiss(value, &rawMantissa, indexMSB);
  return mantissa;
}

int mult_buf192(buf192* valueOne, buf192* valueRemd,
            buf192* result) {

  buf192 buf = {0};
  unsigned long long buffer = 0;
  unsigned long long remainder = 0;
  unsigned long long sum = 0;

  buffer = (unsigned long long)valueOne->ieee[0] * (unsigned long long)valueRemd->ieee[0];
  remainder = buffer >> 32;
  buf.ieee[0] = buffer & 0xFFFFFFFF;
  
  buffer = (unsigned long long)valueOne->ieee[0] * (unsigned long long)valueRemd->ieee[1];
  sum = remainder + (buffer & 0xFFFFFFFF);
  remainder = (remainder >> 32 )+ (buffer >> 32) + (sum >> 32);
  buffer = (unsigned long long)valueOne->ieee[1] * (unsigned long long)valueRemd->ieee[0];
  sum = sum + (buffer & 0xFFFFFFFF);
  remainder = remainder + (buffer >> 32) + (sum >> 32);
  buf.ieee[1] = sum & 0xFFFFFFFF;

  buffer = (unsigned long long)valueOne->ieee[0] * (unsigned long long)valueRemd->ieee[2];
  sum = remainder + (buffer & 0xFFFFFFFF);
  remainder = (remainder >> 32) + (buffer >> 32) + (sum >> 32);
  buffer = (unsigned long long)valueOne->ieee[1] * (unsigned long long)valueRemd->ieee[1];
  sum = sum + (buffer & 0xFFFFFFFF);
  remainder = remainder + (buffer >> 32) +( sum >> 32);
  buffer = (unsigned long long)valueOne->ieee[2] * (unsigned long long)valueRemd->ieee[0];
  sum = sum + (buffer & 0xFFFFFFFF);
  remainder = remainder + (buffer >> 32) + (sum >> 32);
  buf.ieee[2] = sum & 0xFFFFFFFF;

  buffer = (unsigned long long)valueOne->ieee[1] * (unsigned long long)valueRemd->ieee[2];
  sum = remainder + (buffer & 0xFFFFFFFF);
  remainder = (remainder >> 32 )+ (buffer >> 32) + (sum >> 32);
  buffer = (unsigned long long)valueOne->ieee[2] * (unsigned long long)valueRemd->ieee[1];
  sum = sum + (buffer & 0xFFFFFFFF);
  remainder = remainder + (buffer >> 32) + (sum >> 32);
  buf.ieee[3] = sum & 0xFFFFFFFF;

  buffer = (unsigned long long)valueOne->ieee[2] * (unsigned long long)valueRemd->ieee[2];
  sum = remainder + (buffer & 0xFFFFFFFF);
  remainder = (remainder >> 32 )+( buffer >> 32) + (sum >> 32);
  buf.ieee[4] = sum & 0xFFFFFFFF;

  buf.ieee[5] = remainder & 0xFFFFFFFF;
  
  for(int i = 0; i < SIZE_BUF192; i++) {
    result->ieee[i] = buf.ieee[i];
  }

  return OK;
}

int alignment_number(buf192* value, int targetSCALE, buf192* buffer){
  int degree = targetSCALE - (value->data & 255);
  buf192 buf = get_degree_10(&degree);
  mult_buf192(value, &buf, buffer);
  return OK;
}

int alignment_number_buf256(s21_decimal* value, int targetSCALE, unsigned int buffer[8]){
  int degree = targetSCALE - (value->data & 255);
  buf192 buf = get_degree_10(&degree);
  buf192 number = {0};
  convert_decimal_to_buf(value, &number);
  mult_buf192(&number, &buf, &buf);

  for(int i = 0; i < 6; i++) {
    buffer[i] = buf.ieee[i];
  }

  return OK;
}

int s21_add(s21_decimal* valueOne, s21_decimal* valueRemd, s21_decimal* result) {
  if(valueOne == NULL || valueRemd == NULL || result == NULL) return ERROR;

  if(decimal_is_zero(valueOne)) {
    *result = *valueRemd;
    return OK;
  }
  if(decimal_is_zero(valueRemd)) {
    *result = *valueOne;
    return OK;
  } 

  int diffONE = ((valueOne->data & 0x007F0000) >> 16) - ((valueRemd->data & 0x007F0000) >> 16);  
  int diffTWO = ((valueRemd->data & 0x007F0000) >> 16) - ((valueOne->data & 0x007F0000) >> 16);   
  result->data = (((valueOne->data >> 16) & 255) - diffONE) << 16;

  unsigned int maskONE = -((valueOne->data & 0x80000000) >> 31);
  unsigned int maskTWO = -((valueRemd->data & 0x80000000) >> 31);
  
  diffONE = -diffONE & -(diffONE < 0);
  diffTWO = -diffTWO & -(diffTWO < 0);

  unsigned int bufONE[8] = {0};
  unsigned int bufTWO[8] = {0};

  alignment_number_buf256(valueOne, diffONE, bufONE);
  alignment_number_buf256(valueRemd, diffTWO, bufTWO);

  for(int i = 0; i < 8; i++) {
    bufONE[i] = bufONE[i] ^ maskONE;
    bufTWO[i] = bufTWO[i] ^ maskTWO; 
  }
  increment_256(bufONE, maskONE);
  increment_256(bufTWO, maskTWO);

  unsigned long long buffer = 0;
  for(int i = 0; i < 8; i++) {
    buffer += (unsigned long long)bufONE[i] + (unsigned long long)bufTWO[i];
    bufONE[i] = buffer & 0xFFFFFFFF;
    buffer = buffer >> 32;
  }

  int maskRES = -((bufONE[7] & 0x80000000) >> 31);
  result->data |= (1 & maskRES) << 31;
  for(int i = 0; i < 8; i++) {
    bufONE[i] = bufONE[i] ^ maskRES;
  }
  increment_256(bufONE, maskRES);

  normalization256(bufONE, result);
  
  return OK;
}

int s21_sub(s21_decimal* valueOne, s21_decimal* valueRemd, s21_decimal* result) {

}

int s21_mul(s21_decimal* valueOne, s21_decimal* valueRemd,
            s21_decimal* result) {
              
  if(valueOne == NULL || valueRemd == NULL || result == NULL) return ERROR;
  if(((valueOne->data & 0x007F0000) + (valueRemd->data & 0x007F0000)) > 0x001C0000) return UNDER; //0x1C0000  = 28
  unsigned int sign = valueOne->data & 0x80000000 ^ valueRemd->data & 0x80000000;
  result->data = (valueOne->data & 0x007F0000) + (valueRemd->data & 0x007F0000) + sign;

  buf192 buf = {0};
  unsigned long long buffer = 0;
  unsigned long long remainder = 0;
  unsigned long long sum = 0;

  buffer = (unsigned long long)valueOne->ieee[0] * (unsigned long long)valueRemd->ieee[0];
  remainder = buffer >> 32;
  buf.ieee[0] = buffer & 0xFFFFFFFF;
  
  buffer = (unsigned long long)valueOne->ieee[0] * (unsigned long long)valueRemd->ieee[1];
  sum = remainder + (buffer & 0xFFFFFFFF);
  remainder = (remainder >> 32 )+ (buffer >> 32) + (sum >> 32);
  buffer = (unsigned long long)valueOne->ieee[1] * (unsigned long long)valueRemd->ieee[0];
  sum = sum + (buffer & 0xFFFFFFFF);
  remainder = remainder + (buffer >> 32) + (sum >> 32);
  buf.ieee[1] = sum & 0xFFFFFFFF;

  buffer = (unsigned long long)valueOne->ieee[0] * (unsigned long long)valueRemd->ieee[2];
  sum = remainder + (buffer & 0xFFFFFFFF);
  remainder = (remainder >> 32) + (buffer >> 32) + (sum >> 32);
  buffer = (unsigned long long)valueOne->ieee[1] * (unsigned long long)valueRemd->ieee[1];
  sum = sum + (buffer & 0xFFFFFFFF);
  remainder = remainder + (buffer >> 32) +( sum >> 32);
  buffer = (unsigned long long)valueOne->ieee[2] * (unsigned long long)valueRemd->ieee[0];
  sum = sum + (buffer & 0xFFFFFFFF);
  remainder = remainder + (buffer >> 32) + (sum >> 32);
  buf.ieee[2] = sum & 0xFFFFFFFF;

  buffer = (unsigned long long)valueOne->ieee[1] * (unsigned long long)valueRemd->ieee[2];
  sum = remainder + (buffer & 0xFFFFFFFF);
  remainder = (remainder >> 32 )+ (buffer >> 32) + (sum >> 32);
  buffer = (unsigned long long)valueOne->ieee[2] * (unsigned long long)valueRemd->ieee[1];
  sum = sum + (buffer & 0xFFFFFFFF);
  remainder = remainder + (buffer >> 32) + (sum >> 32);
  buf.ieee[3] = sum & 0xFFFFFFFF;

  buffer = (unsigned long long)valueOne->ieee[2] * (unsigned long long)valueRemd->ieee[2];
  sum = remainder + (buffer & 0xFFFFFFFF);
  remainder = (remainder >> 32 )+( buffer >> 32) + (sum >> 32);
  buf.ieee[4] = sum & 0xFFFFFFFF;

  buf.ieee[5] = remainder & 0xFFFFFFFF;
  
  int res = (buf.ieee[3] > 0) || (buf.ieee[4] > 0) || (buf.ieee[5] > 0);
  res += res && (sign >> 31); 

  for(int i = 0; i < SIZE_DECIMAL; i++) {
    result->ieee[i] = buf.ieee[i];
  }

  return res;
}

int s21_is_less(s21_decimal* valueOne, s21_decimal* valueTwo) {
  if(valueOne == NULL || valueTwo == NULL) return ERROR;
  if(decimal_is_zero(valueOne) && decimal_is_zero(valueTwo)) return FALSE;
  if((valueOne->data & 0x80000000) && !(valueTwo->data & 0x80000000)) return TRUE;
  if(!(valueOne->data & 0x80000000) && (valueTwo->data & 0x80000000)) return FALSE;

  buf192 one = {0};
  convert_decimal_to_buf(valueOne, &one);
  buf192 two = {0};
  convert_decimal_to_buf(valueTwo, &two);
  if((one.data & 255) < (two.data & 255)) {
    alignment_number(&one, (two.data & 255), &one);
  }

  if((two.data & 255) < (one.data & 255)) {
    alignment_number(&two, (one.data & 255), &two);
  }

  __m256i a = _mm256_loadu_si256((__m256i*)&one);
  __m256i b = _mm256_loadu_si256((__m256i*)&two);
  __m256i maskXOR = _mm256_set1_epi32(0x80000000);
  a = _mm256_xor_si256(a, maskXOR);
  b = _mm256_xor_si256(b, maskXOR);
  __m256i less = _mm256_cmpgt_epi32(b, a);
  __m256i great = _mm256_cmpgt_epi32(a, b);
  int maskLESS = _mm256_movemask_epi8(less);
  int maskGREAT = _mm256_movemask_epi8(great);

  int result =  (maskLESS > maskGREAT) ? TRUE : FALSE;
  int equal = maskLESS == maskGREAT;
  int number_is_negative = (valueOne->data & 0x80000000) && (valueTwo->data & 0x80000000);
  result = (result ^ number_is_negative) && !equal;

  return result;
}

int s21_from_float_to_decimal(float src, s21_decimal* dst) {
  if (dst == NULL) return ERROR;
  if(src == 0.0 || src == -0.0){
    dst->data = 0;
    dst->ieee[0] = 0; dst->ieee[1] = 0; dst->ieee[2] = 0;
    return 1;
  }

  unsigned int exponent = 0;
  unsigned int mantissa = 0;

  extraction_data_from_fl(src, &mantissa, &exponent);
  dst->data = exponent & 0x80000000;
  exponent &= ~(1 << 8);

  int sizeShift = 23 - (exponent - 127);
  int targetScale = 7 - (((int)exponent - 127) * 0.301);

  buf192 buffer = get_degree_10(&targetScale);
  buffer.data = targetScale;
  mult_mantissa_on_targ_degree(&buffer, mantissa);
  
  if (sizeShift < 0) {
    shift_left(&buffer, -sizeShift);
  }
  if (sizeShift > 0) {
    shift_right(&buffer, sizeShift);
  }

  return normalization(&buffer, dst);
}

int s21_from_decimal_to_float(s21_decimal* src, float* dst) {
  if (src == NULL || dst == NULL) return ERROR;

  union bit bits = {0};
  bits.bit = (src->data & 0x80000000);

  if(decimal_is_zero(src)){
    *dst = bits.fl;
    return OK;
  }

  buf192 buffer = get_negative_degree_10(((src->data >> 16) & 0xFF));
  mult_on_negativ_deggree(&buffer, src);
  int posMSB = 223;
  int mantissa = get_mantissa(&buffer, &posMSB);

  bits.bit = (mantissa & 0x7FFFFF) | (posMSB & 255) << 23;
  *dst = bits.fl;
  return OK;
}


int div_knut( s21_decimal* devidend, s21_decimal* divisor) {
  s21_decimal quotient = {0};
  //in process
}