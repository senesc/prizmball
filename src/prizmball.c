#include <fxcg/display.h>
#include <fxcg/keyboard.h>
#include <fxcg/misc.h>
#include <fxcg/rtc.h>
#include <fxcg/system.h>
#include <stdlib.h>

#define true 1
#define false 0
#define STEPS 20

#define FK__ABT 509
#define FK__RUN 404

/* void fillArea(unsigned x, unsigned y, unsigned w, unsigned h, unsigned short col) */
/* { */
/* 	unsigned short* s = (unsigned short*)GetVRAMAddress(); */
/* 	s += (y * 384) + x; */
/* 	while (h--) { */
/* 		unsigned w2 = w; */
/* 		while (w2--) */
/* 			*s++ = col; */
/* 		s += 384 - w; */
/* 	} */
/* } */

/* void showFunc(int offset) */
/* { */
/* 	unsigned char str[15]; */
/* 	for (int i = 0; i < 15; i++) { */
/* 		str[i] = ' '; */
/* 	} */
/* 	itoa(offset, str + 3); */
/* 	PrintXY(0, 4, str, 1, 5); */
/* 	int fKeys[6]; */
/* 	for (int i = 0; i < 6; i++) { */
/* 		GetFKeyPtr(offset+i, fKeys+i); */
/* 		FKey_Display(i, fKeys[i]); */
/* 	} */
/* 	Bdisp_PutDisp_DD(); */
/* } */
char results[20][26] = {
	"It is certain",
	"Reply hazy, try again",
	"Don’t count on it",
	"It is decidedly so",
	"Ask again later",
	"My reply is no",
	"Without a doubt",
	"Better not tell you now",
	"My sources say no",
	"Yes definitely",
	"Cannot predict now",
	"Outlook not so good",
	"You may rely on it",
	"Concentrate and ask again",
	"Very doubtful",
	"As I see it, yes",
	"Most likely",
	"Outlook good",
	"Yes",
	"Signs point to yes"
};

int main(void)
{
	Bdisp_AllClr_VRAM();
	PrintXY(0, 1, "###Press F1, then shake ", 0, 0);
	PrintXY(0, 2, "###the 8ball by pressing", 0, 0);
	PrintXY(0, 3, "###the arrow keys.", 0, 0);

	Bdisp_PutDisp_DD();

	// Painting the F-keys icons
	int fKeys[3];
	GetFKeyPtr(FK__RUN, fKeys);
	GetFKeyPtr(FK__ABT, fKeys + 1);
	GetFKeyPtr(0, fKeys+2);
	FKey_Display(0, (int*) fKeys[0]);
	FKey_Display(5, (int*) fKeys[1]);

	int key;
	while (true) {
		GetKey(&key);

		if (key == KEY_CTRL_F1) {
			// Start calculating a prediction
			int progress = 0;
			short showPrediction = true;
			int last_key = 0;
			unsigned int seed = 0;
			while (true) {
				ProgressBar2(" Shake the 8ball", progress, STEPS);

				GetKey(&key);
				if (key == KEY_CTRL_AC) {
					showPrediction = false;
					break;
				} else if (key == KEY_CTRL_UP || key == KEY_CTRL_DOWN || key == KEY_CTRL_LEFT || key == KEY_CTRL_RIGHT) {
					seed += (progress + 10) * (key - 30000);
					last_key = key;
					if (++progress >= STEPS) {
						break;
					}
				}
			}

			MsgBoxPop();
			Bdisp_PutDisp_DD();

			if (showPrediction) {
				HourGlass();
				int ticks = RTC_GetTicks();
				seed += GetMainBatteryVoltage(1);
				unsigned int hour[4];
				RTC_GetTime(hour, hour + 1, hour + 2, hour + 3);
				seed += hour[2] * 100 + hour[3] * 1000 + hour[1];

				while (true) {
					HourGlass();
					if (RTC_Elapsed_ms(ticks, 1300))
						break;
				}
				sys_srand(seed);
				unsigned short outc = sys_rand() % 20;
				MsgBoxPush(3);
				int x = 50;
				int y = 70;
				PrintMini(&x, &y, results[outc], 0, 0xFFFFFFFF, 0, 0, 0, 0xFFFFFFFF, 1, 0);
				Bdisp_PutDisp_DD();
				while (true) {
					GetKey(&key);
					if (key == KEY_CTRL_AC || key == KEY_CTRL_EXIT) {
						break;
					}
				}
				MsgBoxPop();
			}
		} else if (key == KEY_CTRL_F6) {
			// Show "About" page

			SaveVRAM_1();
			Bdisp_Fill_VRAM(0xFFFFFFFF, 2);
			Bdisp_PutDisp_DD();
			FKey_Display(5, (int*)fKeys[2]);
			int x = 0, y = 0;
			PrintMini(&x, &y, "Made with <3 by github.com/senesc.", 0, 0xFFFFFFFF, 0, 0, 0, 0xFFFFFFFF, 1, 0);
			x = 0;
			y += 18;
			PrintMini(&x, &y, "To Dario.", 0, 0xFFFFFFFF, 0, 0, 0, 0xFFFFFFFF, 1, 0);
			x = 295;
			y = 144;
			PrintMini(&x, &y, "ver 1.1", 0, 0xFFFFFFFF, 0, 0, 0, 0xFFFFFFFF, 1, 0);

			while (true) {
				GetKey(&key);
				if (key == KEY_CTRL_F6) {
					LoadVRAM_1();
					FKey_Display(5, (int*)fKeys[0]);
					Bdisp_PutDisp_DD();
					break;
				}
			}
		}
	}

	return 0;
}
