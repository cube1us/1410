//---------------------------------------------------------------------------
#ifndef UI729TAPEH
#define UI729TAPEH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.Dialogs.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.ExtCtrls.hpp>
//---------------------------------------------------------------------------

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

#define DRIVE_LIGHT_READ_COLOR  0x00FFFFFF
#define DRIVE_LIGHT_WRITE_COLOR 0x000000FF
#define DRIVE_LIGHT_OFF_COLOR   0x00A0A0A0


class TFI729 : public TForm
{
__published:	// IDE-managed Components
    TLabel *Unit;
    TUpDown *UnitDial;
    TButton *LoadRewind;
    TButton *Start;
    TButton *ChangeDensity;
    TButton *Unload;
    TButton *Reset;
    TLabel *Ready;
    TLabel *Select;
    TLabel *FileProtect;
    TLabel *TapeIndicate;
    TButton *ChannelSelect;
    TLabel *Label1;
    TLabel *HighDensity;
    TButton *Mount;
    TOpenDialog *FileMountDialog;
    TLabel *Filename;
    TLabel *RecordNum;
	TShape *DriveLight10;
	TShape *DriveLight11;
	TShape *DriveLight12;
	TShape *DriveLight13;
	TShape *DriveLight14;
	TShape *DriveLight16;
	TShape *DriveLight15;
	TShape *DriveLight17;
	TShape *DriveLight18;
	TShape *DriveLight19;
	TShape *DriveLight20;
	TShape *DriveLight21;
	TShape *DriveLight22;
	TShape *DriveLight23;
	TShape *DriveLight24;
	TShape *DriveLight26;
	TShape *DriveLight25;
	TShape *DriveLight27;
	TShape *DriveLight28;
	TShape *DriveLight29;
	TLabel *LabelDriveLightNumbers;
	TLabel *LabelDriveLightsCh1;
	TLabel *LabelDriveLightsCh2;
    void __fastcall UnitDialClick(TObject *Sender, TUDBtnType Button);
    void __fastcall LoadRewindClick(TObject *Sender);
    void __fastcall StartClick(TObject *Sender);
    void __fastcall ChangeDensityClick(TObject *Sender);
    void __fastcall UnloadClick(TObject *Sender);
    void __fastcall ResetClick(TObject *Sender);
    void __fastcall ChannelSelectClick(TObject *Sender);
    void __fastcall MountClick(TObject *Sender);
private:	// User declarations

    int current_channel;
    int current_unit;
    TTapeTAU *TAU[MAXCHANNEL];
	TTapeUnit *TapeUnit;
	TShape *Ch1Lights[10], *Ch2Lights[10];
	int LastCh1Light, LastCh2Light;

public:		// User declarations

    __fastcall TFI729(TComponent* Owner);
    void SetTAU(TTapeTAU *TAU,int channel);
	void Display();
	void ResetDriveLight(int channel);
    void SetDriveLight(int channel, int drive, bool writing);
};
//---------------------------------------------------------------------------
extern PACKAGE TFI729 *FI729;
//---------------------------------------------------------------------------
#endif
