#ifndef GLYPH_H
#define GLYPH_H

#include <lib/types/int.h>

struct glyphs {
	const volatile uint8 *character_table[128];

	const volatile uint8 new_line[8];

	const volatile uint8 space[8];

	const volatile uint8 a[8];
	const volatile uint8 b[8];
	const volatile uint8 c[8];
	const volatile uint8 d[8];
	const volatile uint8 e[8];
	const volatile uint8 f[8];
	const volatile uint8 g[8];
	const volatile uint8 h[8];
	const volatile uint8 i[8];
	const volatile uint8 j[8];
	const volatile uint8 k[8];
	const volatile uint8 l[8];
	const volatile uint8 m[8];
	const volatile uint8 n[8];
	const volatile uint8 o[8];
	const volatile uint8 p[8];
	const volatile uint8 q[8];
	const volatile uint8 r[8];
	const volatile uint8 s[8];
	const volatile uint8 t[8];
	const volatile uint8 u[8];
	const volatile uint8 v[8];
	const volatile uint8 w[8];
	const volatile uint8 x[8];
	const volatile uint8 y[8];
	const volatile uint8 z[8];

	const volatile uint8 A[8];
	const volatile uint8 B[8];
	const volatile uint8 C[8];
	const volatile uint8 D[8];
	const volatile uint8 E[8];
	const volatile uint8 F[8];
	const volatile uint8 G[8];
	const volatile uint8 H[8];
	const volatile uint8 I[8];
	const volatile uint8 J[8];
	const volatile uint8 K[8];
	const volatile uint8 L[8];
	const volatile uint8 M[8];
	const volatile uint8 N[8];
	const volatile uint8 O[8];
	const volatile uint8 P[8];
	const volatile uint8 Q[8];
	const volatile uint8 R[8];
	const volatile uint8 S[8];
	const volatile uint8 T[8];
	const volatile uint8 U[8];
	const volatile uint8 V[8];
	const volatile uint8 W[8];
	const volatile uint8 X[8];
	const volatile uint8 Y[8];
	const volatile uint8 Z[8];

	const volatile uint8 zero[8];
	const volatile uint8 one[8];
	const volatile uint8 two[8];
	const volatile uint8 three[8];
	const volatile uint8 four[8];
	const volatile uint8 five[8];
	const volatile uint8 six[8];
	const volatile uint8 seven[8];
	const volatile uint8 eight[8];
	const volatile uint8 nine[8];

	const volatile uint8 exclamation[8];
	const volatile uint8 quotation_mark[8];
	const volatile uint8 number_sign[8];
	const volatile uint8 dollar[8];
	const volatile uint8 percent[8];
	const volatile uint8 ampersand[8];
	const volatile uint8 apostrophe[8];
	const volatile uint8 left_parenthesis[8];
	const volatile uint8 right_parenthesis[8];
	const volatile uint8 asterisk[8];
	const volatile uint8 plus[8];
	const volatile uint8 comma[8];
	const volatile uint8 hyphen[8];
	const volatile uint8 period[8];
	const volatile uint8 slash[8];
	const volatile uint8 colon[8];
	const volatile uint8 semicolon[8];
	const volatile uint8 less_than[8];
	const volatile uint8 equals[8];
	const volatile uint8 greater_than[8];
	const volatile uint8 question_mark[8];
	const volatile uint8 at_sign[8];
	const volatile uint8 left_bracket[8];
	const volatile uint8 backslash[8];
	const volatile uint8 right_bracket[8];
	const volatile uint8 caret[8];
	const volatile uint8 underscore[8];
	const volatile uint8 grave_accent[8];
	const volatile uint8 left_brace[8];
	const volatile uint8 pipe[8];
	const volatile uint8 right_brace[8];
	const volatile uint8 tilde[8];
};

#endif
