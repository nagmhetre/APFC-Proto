#ifndef KEY_INPUT_H
#define KEY_INPUT_H

#define KEY_01         249U
#define KEY_02         225U
#define KEY_03         240U
#define KEY_04         227U

#define KEY_01_READ       (GPIO_readPin(KEY_01))
#define KEY_02_READ       (GPIO_readPin(KEY_02))
#define KEY_03_READ       (GPIO_readPin(KEY_03))
#define KEY_04_READ       (GPIO_readPin(KEY_04))

#define SHORT_PRESS_DEBOUNCE        25
#define LONG_PRESS_DEBOUNCE         500

extern uint16_t KEY_01_DEBOUNCE_TIME, KEY_02_DEBOUNCE_TIME, KEY_03_DEBOUNCE_TIME, KEY_04_DEBOUNCE_TIME;
extern uint8_t KEY_01_RELEASE_DEBOUNCE_TIME, KEY_02_RELEASE_DEBOUNCE_TIME, KEY_03_RELEASE_DEBOUNCE_TIME, KEY_04_RELEASE_DEBOUNCE_TIME;


void Key_Init(void);
void Key_Enable(void);
void Key_Scan(void);
void Key_Action(void);


typedef union{
    struct{
		uint32_t bit0		: 1;
		uint32_t bit1		: 1;
		uint32_t bit2		: 1;
		uint32_t bit3		: 1;
		uint32_t bit4		: 1;
		uint32_t bit5		: 1;
		uint32_t bit6		: 1;
		uint32_t bit7		: 1;
		uint32_t bit8		: 1;
		uint32_t bit9		: 1;
		uint32_t bit10		: 1;
		uint32_t bit11		: 1;
		uint32_t bit12		: 1;
		uint32_t bit13		: 1;
		uint32_t bit14		: 1;
		uint32_t bit15		: 1;
		uint32_t bit16		: 1;
		uint32_t bit17		: 1;
		uint32_t bit18		: 1;
		uint32_t bit19		: 1;
		uint32_t bit20		: 1;
		uint32_t bit21		: 1;
		uint32_t bit22		: 1;
		uint32_t bit23		: 1;
		uint32_t bit24		: 1;
		uint32_t bit25		: 1;
		uint32_t bit26		: 1;
		uint32_t bit27		: 1;
		uint32_t bit28		: 1;
		uint32_t bit29		: 1;
		uint32_t bit30		: 1;
		uint32_t bit31		: 1;
    }Flags1;
    uint32_t key_flag;
}KEYS_FLAGS;

extern KEYS_FLAGS sKEYS_FLAGS;

#define	KEY_01_SHORT_EN_flag             sKEYS_FLAGS.Flags1.bit0
#define	KEY_01_LONG_EN_flag              sKEYS_FLAGS.Flags1.bit1
#define	KEY_01_LONG_TEMP_EN_flag         sKEYS_FLAGS.Flags1.bit2
#define	KEY_01_SHORT_SET_flag            sKEYS_FLAGS.Flags1.bit3
#define	KEY_01_LONG_SET_flag             sKEYS_FLAGS.Flags1.bit4
#define	KEY_01_RELEASE_flag              sKEYS_FLAGS.Flags1.bit5

#define	KEY_02_SHORT_EN_flag             sKEYS_FLAGS.Flags1.bit8
#define	KEY_02_LONG_EN_flag              sKEYS_FLAGS.Flags1.bit9
#define	KEY_02_LONG_TEMP_EN_flag         sKEYS_FLAGS.Flags1.bit10
#define	KEY_02_SHORT_SET_flag            sKEYS_FLAGS.Flags1.bit11
#define	KEY_02_LONG_SET_flag             sKEYS_FLAGS.Flags1.bit12
#define	KEY_02_RELEASE_flag              sKEYS_FLAGS.Flags1.bit13

#define	KEY_03_SHORT_EN_flag             sKEYS_FLAGS.Flags1.bit16
#define	KEY_03_LONG_EN_flag              sKEYS_FLAGS.Flags1.bit17
#define	KEY_03_LONG_TEMP_EN_flag         sKEYS_FLAGS.Flags1.bit18
#define	KEY_03_SHORT_SET_flag            sKEYS_FLAGS.Flags1.bit19
#define	KEY_03_LONG_SET_flag             sKEYS_FLAGS.Flags1.bit20
#define	KEY_03_RELEASE_flag              sKEYS_FLAGS.Flags1.bit21

#define	KEY_04_SHORT_EN_flag             sKEYS_FLAGS.Flags1.bit24
#define	KEY_04_LONG_EN_flag              sKEYS_FLAGS.Flags1.bit25
#define	KEY_04_LONG_TEMP_EN_flag         sKEYS_FLAGS.Flags1.bit26
#define	KEY_04_SHORT_SET_flag            sKEYS_FLAGS.Flags1.bit27
#define	KEY_04_LONG_SET_flag             sKEYS_FLAGS.Flags1.bit28
#define	KEY_04_RELEASE_flag              sKEYS_FLAGS.Flags1.bit29


#endif /* KEY_INPUT_H */

//--------------------------------------------------------------------------------------------------------------------------------------------------------------
/*[-] END OF FILE [-]*/

