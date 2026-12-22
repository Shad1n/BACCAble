/*
 * processingMessage0x00000226.c
 *
 *  Created on: May 3, 2025
 *      Author: GauchoHP
 */

#include "processingMessage0x000000FC.h"
#include "stageg_ign_diag.h"

void processingMessage0x000000FC(){

	//message to dashboard containing rpm speed and not only
	#if (defined(C1baccable) || defined(C2baccable))
		if(rx_msg_header.DLC>=2){
            #if defined(C1baccable)
            stageg_ign_diag_note_0fc();
            #endif
			currentRpmSpeed=(rx_msg_data[0] *256 + (rx_msg_data[1] & ~0x3) )/4; //extract rpm speed
			//onboardLed_blue_on();
			#if defined(C1baccable)
				nativeMaxHoldUpdate(1); //power CV depends on RPM: update max hold at extraction
			#endif
		}
	#endif
	#if defined(C2baccable)
		if(currentRpmSpeed< 400 ){
			if(ESCandTCinversion!=0) ESCandTCinversion=0;
			if(DynoModeEnabled!=0){
				DynoModeEnabled=0;
				// Gaucho: notify C1 when engine-off clears the local Dyno state.
				// @Shadin: Port the upstream status notification only; keep existing RPM and ignition handling.
				uint8_t tmpArrDynoOff[2]={C1BusID,C1cmdDynoNotActive};
				addToUARTSendQueue(tmpArrDynoOff, 2);
			}
			if(front_brake_forced!=0) front_brake_forced=255;
		}
		// @netzmark: used by PDC DISABLE code (pdcAutoDisable)
		// Reverse gear on C2 detection
		if(rx_msg_header.DLC >= 4) {
			// Gaucho: extract the two-bit reverse gear field, not unrelated bits.
			// @Shadin: Adapt the upstream mask to the Netzmark PDC input; retain raw 2/3
			// so an unknown state is not interpreted as confirmed non-reverse (0).
			reverseGearActive = (rx_msg_data[3] >> 2) & 0x03u; // 0=not engaged, 1=reverse, 2/3=other
		}
		// @netzmark - end
	#endif
	#if defined(C1baccable)
        if(rx_msg_header.DLC >= 5u) {
            /* StopStart status: byte3 bit0 + byte4 bit7 (raw 2-bit value). */
            uint8_t ss=(uint8_t)((rx_msg_data[3] & 1u) | ((rx_msg_data[4] >> 6) & 2u));
            stageg_ign_diag_note_stopstart(ss);
        }
		if(currentRpmSpeed<400){
			/* @Shadin: A Start/Stop auto-stop also drops RPM below 400.
			 * Keep the one-shot disable latch; only confirmed ignition return rearms it. */
			requestToDisableStartAndStop=0; //re set request trigger

			if(_4wd_disabled>0){
				//disable 4dw function
				_4wd_disabled=0; //disable 4dw function
				dashboard_main_menu_array[8][4]=' '; //enabled
				dashboard_main_menu_array[8][5]='E';
				dashboard_main_menu_array[8][6]='n';
				commandsMenuEnabled=1;//enable menu commands
			}

			/* @Shadin: A Start/Stop auto-stop must not clear the BACCAble
			 * dashboard text. Ignition OFF already hides the HU display. */
			engineOnSinceMoreThan5seconds=0; //engine is off
		}else{
			if(engineOnSinceMoreThan5seconds<500) engineOnSinceMoreThan5seconds++; //engine is rotating. increase it (this message arrives each 10msec, so if >500, 5 seconds has elapsed)
		}
	#endif

	//engine speed fail is on byte1 bit 1.
	//engine StopStart Status is on byte 1 bit 0 and byte 2 bit 7
	//engine Status is on byte 2 bit 6 and bit 5.
	//gas pedal position is on byte 2 from bit 4 to 0 and byte 3 from bit 7 to 5.
	//gas pedal position fail is on byte3 bit 4.
	//reverse gear is on byte3, bit 3 and 2 (value 1=inserted). on C2
	//alternator fail is on byte 3, bit1.
	//stopStart status is on byte3 bit 0 and byte4 bit7.
	//CC brake intervention request is on byte 4, bit5
	//bank deactivation status is on byte5, bit 7 and 6
	//CC brake intervention is on byte 5 from bit 5 to 0 and byte 6 from bit 7 to 4.

}
