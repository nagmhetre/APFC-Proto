#include "driverlib.h"
#include "device.h"
#include "key_input.h"

KEYS_FLAGS sKEYS_FLAGS;

uint16_t KEY_01_DEBOUNCE_TIME, KEY_02_DEBOUNCE_TIME, KEY_03_DEBOUNCE_TIME, KEY_04_DEBOUNCE_TIME;
uint8_t KEY_01_RELEASE_DEBOUNCE_TIME, KEY_02_RELEASE_DEBOUNCE_TIME, KEY_03_RELEASE_DEBOUNCE_TIME, KEY_04_RELEASE_DEBOUNCE_TIME;

void Key_Init(void){
    //Disable analog mode -> digital input path enabled.
    GPIO_setAnalogMode(KEY_01, GPIO_ANALOG_DISABLED);
    GPIO_setDirectionMode(KEY_01, GPIO_DIR_MODE_IN);
    GPIO_setAnalogMode(KEY_02, GPIO_ANALOG_DISABLED);
    GPIO_setDirectionMode(KEY_02, GPIO_DIR_MODE_IN);
    GPIO_setAnalogMode(KEY_03, GPIO_ANALOG_DISABLED);
    GPIO_setDirectionMode(KEY_03, GPIO_DIR_MODE_IN);
    GPIO_setAnalogMode(KEY_04, GPIO_ANALOG_DISABLED);
    GPIO_setDirectionMode(KEY_04, GPIO_DIR_MODE_IN);
}

void Key_Enable(void){  
    KEY_01_SHORT_EN_flag = 0;
    KEY_01_LONG_EN_flag = 0;
    KEY_02_SHORT_EN_flag = 0;
    KEY_02_LONG_EN_flag = 0;
    KEY_03_SHORT_EN_flag = 0;
    KEY_03_LONG_EN_flag = 0;
    KEY_04_SHORT_EN_flag = 0;
    KEY_04_LONG_EN_flag = 0;

    // Enable key scanning in particular state machine as per UI
}

void Key_Action(void){
    if(KEY_01_SHORT_SET_flag && KEY_01_RELEASE_flag){
        KEY_01_SHORT_SET_flag = 0;
        // perform Key_01 short press action 
    }
    else if(KEY_01_LONG_SET_flag && KEY_01_RELEASE_flag){
        KEY_01_LONG_SET_flag = 0;
        // perform Key_01 long press action
    }

    if(KEY_02_SHORT_SET_flag && KEY_02_RELEASE_flag){
        KEY_02_SHORT_SET_flag = 0;
        // perform Key_02 short press action
    }
    else if(KEY_02_LONG_SET_flag && KEY_02_RELEASE_flag){
        KEY_02_LONG_SET_flag = 0;
        // perform Key_02 long press action
    }

    if(KEY_03_SHORT_SET_flag && KEY_03_RELEASE_flag){
        KEY_03_SHORT_SET_flag = 0;
        // perform Key_03 short press action
    }
    else if(KEY_03_LONG_SET_flag && KEY_03_RELEASE_flag){
        KEY_03_LONG_SET_flag = 0;
        // perform Key_03 long press action
    }

    if(KEY_04_SHORT_SET_flag && KEY_04_RELEASE_flag){
        KEY_04_SHORT_SET_flag = 0;
        // perform Key_04 short press action
    }
    else if(KEY_04_LONG_SET_flag && KEY_04_RELEASE_flag){
        KEY_04_LONG_SET_flag = 0;
        // perform Key_04 long press action
    }

}

void Key_Scan(void){
    //--------- Key_01 KEY RELEASE SCAN ----------------
    if(KEY_01_READ){
        if(!KEY_01_RELEASE_flag){
            if(KEY_01_RELEASE_DEBOUNCE_TIME == 0){
                KEY_01_RELEASE_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                KEY_01_RELEASE_flag = 1;
            }
            else KEY_01_RELEASE_DEBOUNCE_TIME--;
        }
    }
    else{
        if(KEY_01_RELEASE_flag){
            if(KEY_01_RELEASE_DEBOUNCE_TIME == 0){
                KEY_01_RELEASE_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                KEY_01_RELEASE_flag = 0;
            }
            else KEY_01_RELEASE_DEBOUNCE_TIME--;
        }
    }

    //--------- KEY_01 KEY PRESS SCAN ----------------
    if(KEY_01_LONG_TEMP_EN_flag){
        if(!KEY_01_LONG_SET_flag){  // LONG PRESS DETECTION ENABLED
            if(KEY_01_LONG_EN_flag){
                if(!KEY_01_READ){
                    if(KEY_01_DEBOUNCE_TIME == 0){
                        KEY_01_LONG_SET_flag = 1;
                        KEY_01_LONG_TEMP_EN_flag = 0;
                        KEY_01_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                    }
                    else KEY_01_DEBOUNCE_TIME--;
                }
                else{   // Wait for confirmed key release
                    if(KEY_01_RELEASE_flag){
                        KEY_01_SHORT_SET_flag = 1;
                        KEY_01_LONG_TEMP_EN_flag = 0;
                        KEY_01_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                    }
                }
            }
            else{  // SHORT PRESS ONLY // Wait for confirmed key release
                if(KEY_01_RELEASE_flag){
                    KEY_01_SHORT_SET_flag = 1;
                    KEY_01_LONG_TEMP_EN_flag = 0;
                    KEY_01_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                }
            }
        }
        else{   // LONG PRESS ALREADY DETECTED
            if(KEY_01_RELEASE_flag){
                KEY_01_LONG_TEMP_EN_flag = 0;
                KEY_01_LONG_SET_flag = 0;
                KEY_01_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
            }
        }
    }
    else if(KEY_01_SHORT_EN_flag){
        if(!KEY_01_READ){
            if(KEY_01_DEBOUNCE_TIME == 0){
                KEY_01_LONG_TEMP_EN_flag = 1;
                if(KEY_01_LONG_EN_flag){
                    KEY_01_DEBOUNCE_TIME = LONG_PRESS_DEBOUNCE;
                }
                else{
                    // SHORT PRESS ONLY
                    KEY_01_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                    KEY_01_LONG_SET_flag = 0;
                }
            }
            else KEY_01_DEBOUNCE_TIME--;
        }
        else KEY_01_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
    }


    //--------- Key_02 KEY RELEASE SCAN ----------------
    if(KEY_02_READ){
        if(!KEY_02_RELEASE_flag){
            if(KEY_02_RELEASE_DEBOUNCE_TIME == 0){
                KEY_02_RELEASE_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                KEY_02_RELEASE_flag = 1;
            }
            else KEY_02_RELEASE_DEBOUNCE_TIME--;
        }
    }
    else{
        if(KEY_02_RELEASE_flag){
            if(KEY_02_RELEASE_DEBOUNCE_TIME == 0){
                KEY_02_RELEASE_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                KEY_02_RELEASE_flag = 0;
            }
            else KEY_02_RELEASE_DEBOUNCE_TIME--;
        }
    }

    //--------- KEY_02 KEY PRESS SCAN ----------------
    if(KEY_02_LONG_TEMP_EN_flag){
        if(!KEY_02_LONG_SET_flag){  // LONG PRESS DETECTION ENABLED
            if(KEY_02_LONG_EN_flag){
                if(!KEY_02_READ){
                    if(KEY_02_DEBOUNCE_TIME == 0){
                        KEY_02_LONG_SET_flag = 1;
                        KEY_02_LONG_TEMP_EN_flag = 0;
                        KEY_02_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                    }
                    else KEY_02_DEBOUNCE_TIME--;
                }
                else{   // Wait for confirmed key release
                    if(KEY_02_RELEASE_flag){
                        KEY_02_SHORT_SET_flag = 1;
                        KEY_02_LONG_TEMP_EN_flag = 0;
                        KEY_02_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                    }
                }
            }
            else{  // SHORT PRESS ONLY // Wait for confirmed key release
                if(KEY_02_RELEASE_flag){
                    KEY_02_SHORT_SET_flag = 1;
                    KEY_02_LONG_TEMP_EN_flag = 0;
                    KEY_02_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                }
            }
        }
        else{   // LONG PRESS ALREADY DETECTED
            if(KEY_02_RELEASE_flag){
                KEY_02_LONG_TEMP_EN_flag = 0;
                KEY_02_LONG_SET_flag = 0;
                KEY_02_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
            }
        }
    }
    else if(KEY_02_SHORT_EN_flag){
        if(!KEY_02_READ){
            if(KEY_02_DEBOUNCE_TIME == 0){
                KEY_02_LONG_TEMP_EN_flag = 1;
                if(KEY_02_LONG_EN_flag){
                    KEY_02_DEBOUNCE_TIME = LONG_PRESS_DEBOUNCE;
                }
                else{
                    // SHORT PRESS ONLY
                    KEY_02_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                    KEY_02_LONG_SET_flag = 0;
                }
            }
            else KEY_02_DEBOUNCE_TIME--;
        }
        else KEY_02_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
    }


    //--------- Key_03 KEY RELEASE SCAN ----------------
    if(KEY_03_READ){
        if(!KEY_03_RELEASE_flag){
            if(KEY_03_RELEASE_DEBOUNCE_TIME == 0){
                KEY_03_RELEASE_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                KEY_03_RELEASE_flag = 1;
            }
            else KEY_03_RELEASE_DEBOUNCE_TIME--;
        }
    }
    else{
        if(KEY_03_RELEASE_flag){
            if(KEY_03_RELEASE_DEBOUNCE_TIME == 0){
                KEY_03_RELEASE_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                KEY_03_RELEASE_flag = 0;
            }
            else KEY_03_RELEASE_DEBOUNCE_TIME--;
        }
    }

    //--------- KEY_03 KEY PRESS SCAN ----------------
    if(KEY_03_LONG_TEMP_EN_flag){
        if(!KEY_03_LONG_SET_flag){  // LONG PRESS DETECTION ENABLED
            if(KEY_03_LONG_EN_flag){
                if(!KEY_03_READ){
                    if(KEY_03_DEBOUNCE_TIME == 0){
                        KEY_03_LONG_SET_flag = 1;
                        KEY_03_LONG_TEMP_EN_flag = 0;
                        KEY_03_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                    }
                    else KEY_03_DEBOUNCE_TIME--;
                }
                else{   // Wait for confirmed key release
                    if(KEY_03_RELEASE_flag){
                        KEY_03_SHORT_SET_flag = 1;
                        KEY_03_LONG_TEMP_EN_flag = 0;
                        KEY_03_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                    }
                }
            }
            else{  // SHORT PRESS ONLY // Wait for confirmed key release
                if(KEY_03_RELEASE_flag){
                    KEY_03_SHORT_SET_flag = 1;
                    KEY_03_LONG_TEMP_EN_flag = 0;
                    KEY_03_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                }
            }
        }
        else{   // LONG PRESS ALREADY DETECTED
            if(KEY_03_RELEASE_flag){
                KEY_03_LONG_TEMP_EN_flag = 0;
                KEY_03_LONG_SET_flag = 0;
                KEY_03_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
            }
        }
    }
    else if(KEY_03_SHORT_EN_flag){
        if(!KEY_03_READ){
            if(KEY_03_DEBOUNCE_TIME == 0){
                KEY_03_LONG_TEMP_EN_flag = 1;
                if(KEY_03_LONG_EN_flag){
                    KEY_03_DEBOUNCE_TIME = LONG_PRESS_DEBOUNCE;
                }
                else{
                    // SHORT PRESS ONLY
                    KEY_03_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                    KEY_03_LONG_SET_flag = 0;
                }
            }
            else KEY_03_DEBOUNCE_TIME--;
        }
        else KEY_03_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
    }


    //--------- Key_04 KEY RELEASE SCAN ----------------
    if(KEY_04_READ){
        if(!KEY_04_RELEASE_flag){
            if(KEY_04_RELEASE_DEBOUNCE_TIME == 0){
                KEY_04_RELEASE_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                KEY_04_RELEASE_flag = 1;
            }
            else KEY_04_RELEASE_DEBOUNCE_TIME--;
        }
    }
    else{
        if(KEY_04_RELEASE_flag){
            if(KEY_04_RELEASE_DEBOUNCE_TIME == 0){
                KEY_04_RELEASE_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                KEY_04_RELEASE_flag = 0;
            }
            else KEY_04_RELEASE_DEBOUNCE_TIME--;
        }
    }

    //--------- KEY_04 KEY PRESS SCAN ----------------
    if(KEY_04_LONG_TEMP_EN_flag){
        if(!KEY_04_LONG_SET_flag){  // LONG PRESS DETECTION ENABLED
            if(KEY_04_LONG_EN_flag){
                if(!KEY_04_READ){
                    if(KEY_04_DEBOUNCE_TIME == 0){
                        KEY_04_LONG_SET_flag = 1;
                        KEY_04_LONG_TEMP_EN_flag = 0;
                        KEY_04_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                    }
                    else KEY_04_DEBOUNCE_TIME--;
                }
                else{   // Wait for confirmed key release
                    if(KEY_04_RELEASE_flag){
                        KEY_04_SHORT_SET_flag = 1;
                        KEY_04_LONG_TEMP_EN_flag = 0;
                        KEY_04_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                    }
                }
            }
            else{  // SHORT PRESS ONLY // Wait for confirmed key release
                if(KEY_04_RELEASE_flag){
                    KEY_04_SHORT_SET_flag = 1;
                    KEY_04_LONG_TEMP_EN_flag = 0;
                    KEY_04_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                }
            }
        }
        else{   // LONG PRESS ALREADY DETECTED
            if(KEY_04_RELEASE_flag){
                KEY_04_LONG_TEMP_EN_flag = 0;
                KEY_04_LONG_SET_flag = 0;
                KEY_04_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
            }
        }
    }
    else if(KEY_04_SHORT_EN_flag){
        if(!KEY_04_READ){
            if(KEY_04_DEBOUNCE_TIME == 0){
                KEY_04_LONG_TEMP_EN_flag = 1;
                if(KEY_04_LONG_EN_flag){
                    KEY_04_DEBOUNCE_TIME = LONG_PRESS_DEBOUNCE;
                }
                else{
                    // SHORT PRESS ONLY
                    KEY_04_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
                    KEY_04_LONG_SET_flag = 0;
                }
            }
            else KEY_04_DEBOUNCE_TIME--;
        }
        else KEY_04_DEBOUNCE_TIME = SHORT_PRESS_DEBOUNCE;
    }
}


//--------------------------------------------------------------------------------------------------------------------------------------------------------------
/*[-] END OF FILE [-]*/


