/*
 *  COPYRIGHT 1998, 1999, 2000, 2019 Jay R. Jaeger
 *  
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  (file COPYING.txt) along with this program.  
 *  If not, see <https://www.gnu.org/licenses/>.
*/

//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <dir.h>
#include <stdio.h>

#include "ubcd.h"
#include "UI1410CPUT.h"
#include "UIHOPPER.h"
#include "UI1410CHANNEL.h"
#include "UIPRINTER.h"
#include "UI1403.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"

#include "UI1410DEBUG.h"

TFI1403 *FI1403;

const TColor lampBGColor = (TColor) LAMP_BG_COLOR;

//---------------------------------------------------------------------------
__fastcall TFI1403::TFI1403(TComponent* Owner)
	: TForm(Owner)
{
    Width = 699;
    Left = 930;
    Top = 0;
    Height = 296;
	PrintPosition = 0;
	PrintData = false;
	Line = 1;

   	// WindowState = wsMinimized;
}
//---------------------------------------------------------------------------

bool TFI1403::SendBCD(BCD c) {

    if(PrintPosition < 0 || PrintPosition >= PRINTPOSITIONS) {
        return(false);
    }
	PrintBuffer[PrintPosition++] = c.ToAscii();
    PrintBuffer[PrintPosition] = '\0';
    return(true);
}

bool TFI1403::EndofLine() {

	if(PrintPosition != 0) {
        PrintData = true;
    }
    PrintPosition = 0;
    return(true);
}

bool TFI1403::NextLine() {

	// if(!PrintData || PrintBuffer[0] == '\0') {
		// sprintf(PrintBuffer,"<%d>",Line);
	// }

	if(!PrintData) {
		PrintBuffer[0] = '\0';
	}

    if(Paper -> Lines -> Capacity > PRINTMAXLINES) {
        Paper -> Lines -> Delete(0);
    }
	Paper -> Lines -> Add(PrintBuffer);
    ++Line;
    PrintPosition = 0;
    PrintBuffer[0] = '\0';
    PrintData = false;
    return(true);
}

void __fastcall TFI1403::StartClick(TObject *Sender)
{
	// if(LightPrintCheck -> Enabled || LightEndofForms -> Enabled ||
	//    LightFormsCheck -> Enabled || LightSyncCheck -> Enabled) {
	if(LightPrintCheck -> Font -> Color != lampBGColor ||
	   LightEndofForms -> Font -> Color != lampBGColor ||
	   LightFormsCheck -> Font -> Color != lampBGColor ||
	   LightSyncCheck -> Font -> Color != lampBGColor) {
       return;
    }
	PrinterIODevice -> Start();                 //  If OK, will light READY
}
//---------------------------------------------------------------------------

void __fastcall TFI1403::CheckResetClick(TObject *Sender)
{
	// LightPrintCheck -> Enabled = false;
	// LightEndofForms -> Enabled = false;
	// LightFormsCheck -> Enabled = false;
	// LightSyncCheck -> Enabled = false;
	LightPrintCheck -> Font -> Color = lampBGColor;
	LightEndofForms -> Font -> Color = lampBGColor;
	LightFormsCheck -> Font -> Color = lampBGColor;
	LightSyncCheck -> Font -> Color = lampBGColor;
	PrinterIODevice -> CheckReset();
}
//---------------------------------------------------------------------------

void __fastcall TFI1403::StopClick(TObject *Sender)
{
	PrinterIODevice -> Stop();                      //  Will unlight READY
}
//---------------------------------------------------------------------------

void __fastcall TFI1403::SpaceClick(TObject *Sender)
{
    if(PrinterIODevice -> IsReady()) {
        return;
    }
	PrinterIODevice -> CarriageSpace();
}
//---------------------------------------------------------------------------

void __fastcall TFI1403::CarriageRestoreClick(TObject *Sender)
{
    if(PrinterIODevice -> IsReady()) {
        return;
    }
    PrinterIODevice -> CarriageRestore();
}
//---------------------------------------------------------------------------

void __fastcall TFI1403::CarriageStopClick(TObject *Sender)
{
    PrinterIODevice -> CarriageStop();
}
//---------------------------------------------------------------------------

void __fastcall TFI1403::FileButtonClick(TObject *Sender)
{

    //  If the button says "Disable", we have to close out the existing file.

    if(EnableFile -> Enabled &&
		EnableFile -> Caption.Compare(L"Close") == 0) {
        PrinterIODevice -> FileCaptureClose();
		EnableFile -> Caption = L"Enable";
        EnableFile -> Enabled = false;
    }

    //  Now, send the file name off to the printer to have and to hold

	if(FileOpenDialog -> Execute() &&
		PrinterIODevice -> FileCaptureSet(FileOpenDialog -> FileName)) {
		EnableFile -> Caption = L"Enable";
		EnableFile -> Enabled = true;
	}
}
//---------------------------------------------------------------------------


void __fastcall TFI1403::EnableFileClick(TObject *Sender)
{
	if(EnableFile -> Caption.Compare(L"Close") == 0) {
		PrinterIODevice -> FileCaptureClose();
		EnableFile -> Caption = L"Enable";
	}
	else if(PrinterIODevice -> FileCaptureOpen()) {
		EnableFile -> Caption = L"Close";
    }
}
//---------------------------------------------------------------------------

void __fastcall TFI1403::CarriageTapeClick(TObject *Sender)
{
    int rc;

	if(FileOpenDialog -> Execute()) {
		rc =  PrinterIODevice ->
			SetCarriageTape(FileOpenDialog -> FileName);
        if(rc < 0) {
            DEBUG("Carriage Tape File Error, line %d",-rc);
        }
    }
}
//---------------------------------------------------------------------------

void __fastcall TFI1403::FormsLengthRadioGroupClick(TObject *Sender)
{
	if(FormsLengthRadioGroup -> ItemIndex == 0) {
		PrinterIODevice -> setFormLength(55);
	}
	else {
		PrinterIODevice -> setFormLength(66);
    }
}
//---------------------------------------------------------------------------

//  Clear button does just that...

void __fastcall TFI1403::printerClearButtonClick(TObject *Sender)
{
	Paper -> Clear();
    PrinterIODevice ->setFormLine(1);
}
//---------------------------------------------------------------------------

void __fastcall TFI1403::printerSaveButtonClick(TObject *Sender)
{
	if(PrinterSaveDialog -> Execute()) {
		Paper->Lines->SaveToFile(PrinterSaveDialog -> FileName);
	}
}
//---------------------------------------------------------------------------

