/* GPL-3.0 license only */
/* Copyright: someVeryCoolProgrammer 2026 */

#include <stddef.h>

#include <drivers/fb.h>
#include <logging/print.h>
#include <lib/types/int.h>

#define CHAR_WIDTH 8
#define CHAR_HEIGHT 8

struct glyphs
{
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
};

static struct glyphs glyph = 
{
	.space = {
		0b00000000,
		0b00000000,
		0b00000000,
		0b00000000,
		0b00000000,
		0b00000000,
		0b00000000,
		0b00000000
	},
	
	.a = {
		0b11111111,
		0b00000001,
		0b00000001,
		0b11111111,
		0b10000001,
		0b10000001,
		0b10000001,
		0b11111111
	},
	
	.b = {
		0b10000000,
		0b10000000,
		0b10000000,
		0b11111111,
		0b10000001,
		0b10000001,
		0b10000001,
		0b11111111
	},
	
	.c = {
		0b01111111,
		0b10000000,
		0b10000000,
		0b10000000,
		0b10000000,
		0b10000000,
		0b10000000,
		0b01111111
	},
	
	.d = {
		0b00000001,
		0b00000001,
		0b00000001,
		0b01111111,
		0b10000001,
		0b10000001,
		0b10000001,
		0b01111111,
	},

        .e = {
                0b00111100,
                0b01000010,
                0b01000000,
                0b01111100,
                0b01000000,
                0b01000010,
                0b00111100,
                0b00000000
        },

        .f = {
                0b00011110,
                0b00100000,
                0b00100000,
                0b01111100,
                0b00100000,
                0b00100000,
                0b00100000,
                0b00000000
        },

        .g = {
                0b00111100,
                0b01000010,
                0b01000000,
                0b01011110,
                0b01000010,
                0b00111110,
                0b00000010,
                0b00111100
        },

        .h = {
                0b01000000,
                0b01000000,
                0b01000000,
                0b01111110,
                0b01000010,
                0b01000010,
                0b01000010,
                0b01000010
        },

        .i = {
                0b00011000,
                0b00000000,
                0b00011000,
                0b00011000,
                0b00011000,
                0b00011000,
                0b00111100,
                0b00000000
        },

        .j = {
                0b00001100,
                0b00000000,
                0b00011100,
                0b00001100,
                0b00001100,
                0b00001100,
                0b01001100,
                0b00111000
        },

        .k = {
                0b01000010,
                0b01000100,
                0b01001000,
                0b01110000,
                0b01001000,
                0b01000100,
                0b01000010,
                0b00000000
        },

	.l = {
		0b10000000,
		0b10000000,
		0b10000000,
		0b10000000,
		0b10000000,
		0b10000000,
		0b10000000,
		0b11111000
	},

        .m = {
                0b00000000,
                0b01101100,
                0b01010010,
                0b01010010,
                0b01010010,
                0b01010010,
                0b01010010,
                0b00000000
        },

        .n = {
                0b00000000,
                0b01111100,
                0b01000010,
                0b01000010,
                0b01000010,
                0b01000010,
                0b01000010,
                0b00000000
        },

        .o = {
                0b00111100,
                0b01000010,
                0b01000010,
                0b01000010,
                0b01000010,
                0b01000010,
                0b00111100,
                0b00000000
        },

        .p = {
                0b01111100,
                0b01000010,
                0b01000010,
                0b01111100,
                0b01000000,
                0b01000000,
                0b01000000,
                0b00000000
        },

        .q = {
                0b00111100,
                0b01000010,
                0b01000010,
                0b01000010,
                0b01000010,
                0b00111110,
                0b00000010,
                0b00000010
        },

        .r = {
                0b01111100,
                0b01000010,
                0b01000000,
                0b01000000,
                0b01000000,
                0b01000000,
                0b01000000,
                0b00000000
        },

        .s = {
                0b00111110,
                0b01000000,
                0b01000000,
                0b00111100,
                0b00000010,
                0b00000010,
                0b01111100,
                0b00000000
        },

        .t = {
                0b00011000,
                0b00011000,
                0b01111110,
                0b00011000,
                0b00011000,
                0b00011010,
                0b00001100,
                0b00000000
        },

        .u = {
                0b01000010,
                0b01000010,
                0b01000010,
                0b01000010,
                0b01000010,
                0b01000110,
                0b00111010,
                0b00000000
        },

        .v = {
                0b01000010,
                0b01000010,
                0b01000010,
                0b00100100,
                0b00100100,
                0b00011000,
                0b00011000,
                0b00000000
        },

        .w = {
                0b01000010,
                0b01000010,
                0b01010010,
                0b01010010,
                0b01010010,
                0b01101100,
                0b01000100,
                0b00000000
        },

        .x = {
                0b01000010,
                0b00100100,
                0b00011000,
                0b00011000,
                0b00011000,
                0b00100100,
                0b01000010,
                0b00000000
        },

        .y = {
                0b01000010,
                0b01000010,
                0b01000010,
                0b00111110,
                0b00000010,
                0b00001100,
                0b00111000,
                0b00000000
        },

        .z = {
                0b01111110,
                0b00000110,
                0b00001100,
                0b00011000,
                0b00110000,
                0b01100000,
                0b01111110,
                0b00000000
        },
	
	.character_table = {
		['\n'] = glyph.new_line,
		[' '] = glyph.space,
		['a'] = glyph.a,
                ['b'] = glyph.b,
                ['c'] = glyph.c,
                ['d'] = glyph.d,
		['e'] = glyph.e,
                ['f'] = glyph.f,
                ['g'] = glyph.g,
                ['h'] = glyph.h,
                ['i'] = glyph.i,
                ['j'] = glyph.j,
                ['k'] = glyph.k,
                ['l'] = glyph.l,
                ['m'] = glyph.m,
                ['n'] = glyph.n,
                ['o'] = glyph.o,
                ['p'] = glyph.p,
                ['q'] = glyph.q,
                ['r'] = glyph.r,
                ['s'] = glyph.s,
                ['t'] = glyph.t,
                ['u'] = glyph.u,
                ['v'] = glyph.v,
                ['w'] = glyph.w,
                ['x'] = glyph.x,
                ['y'] = glyph.y,
                ['z'] = glyph.z
        }
};


int
write_char(struct limine_framebuffer *fb, uint32 x, uint32 y, const char character, uint8 r, uint8 g, uint8 b)
{
	if(character == '\n') {
		y += CHAR_HEIGHT;
	}
	
	const volatile uint8 *letter = glyph.character_table[(uint8)character];

	if(letter == NULL) {
		return 1;
	}
		
	for(uint32 i = 0; i < 8; i++) {
		for(uint32 j = 0; j < 8; j++) {
			if(letter[i] & (1u << (7 - j))) {
				draw_pixel(fb, x + j, y + i, r, g, b);
			}
		}
	}
	return 0;
}

int
write_string(struct limine_framebuffer *fb, uint32 x, uint32 y, const char *string, uint8 r, uint8 g, uint8 b)
{
	static uint8 i = 0; 

	uint32 original_value_of_x = x;

	while(*string) {
		if(string[i] == '\n') {
		
			/* You have have caught an important problem.
			 * Only adding 8 is not enough space between 
			 * the first line and the second. So we 
			 * multiply CHAR_HEIGHT by 2. */
			y += (CHAR_HEIGHT * 2);
			
			/* There is trailing white space left so
			 * we subtract 8 from original_value_of_x. */
			x = (original_value_of_x - 8);
		}

		if(write_char(fb, x, y, string[i], r, g, b) == 1) {
			return 1;
		}
	
		x += CHAR_WIDTH; 
		i++;	
	}
	return 0;
}
