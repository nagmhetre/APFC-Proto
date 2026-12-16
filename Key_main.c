#include "driverlib.h"
#include "device.h"
#include "board.h"
#include "c2000ware_libraries.h"
#include "key_input.h"

int main(void){

    Key_Init();
    Key_Enable();
    KEY_01_SHORT_EN_flag = 1;
    KEY_02_SHORT_EN_flag = 1;
    KEY_02_LONG_EN_flag = 1;
    KEY_03_LONG_EN_flag = 1;

    while(1){
        // if(One_mSec_Flag){
        //     One_mSec_Flag = 0;
            Key_Scan();
            Key_Action();
        // }
    }

}
//--------------------------------------------------------------------------------------------------------------------------------------------------------------
/*[-] END OF FILE [-]*/

