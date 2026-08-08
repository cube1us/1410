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

//	This Unit defines the behavior of the 1410 emulator main form

//---------------------------------------------------------------------------
#include <vcl.h>
#pragma hdrstop

#include <dir.h>

#include "ubcd.h"
#include "UI14101.h"

#include "UI1410CPUT.h"
#include "UIHOPPER.h"
#include "UI1410CHANNEL.h"

#include "UITAPEUNIT.h"
#include "UITAPETAU.h"
#include "UI729TAPE.h"

#include "UIREADER.h"
#include "UIPUNCH.h"
#include "UI1402.h"

//---------------------------------------------------------------------------
#pragma resource "*.dfm"

TFI14101 *FI14101;
//---------------------------------------------------------------------------
__fastcall TFI14101::TFI14101(TComponent* Owner)
	: TForm(Owner)
{
}
//---------------------------------------------------------------------------
void __fastcall TFI14101::Load1Click(TObject *Sender)
{

	OpenFileDialog -> Filter = "Core Files (*.cor)|*.cor|All Files (*.*)|*.*";
	if(OpenFileDialog -> Execute()) {
		CPU -> LoadCore(OpenFileDialog -> FileName.c_str(), false);
	}
}
//---------------------------------------------------------------------------
void __fastcall TFI14101::Dump1Click(TObject *Sender)
{
	if(DumpCoreDialog -> Execute()) {
    	CPU -> DumpCore(DumpCoreDialog -> FileName.c_str());
    }
}
//---------------------------------------------------------------------------

void __fastcall TFI14101::ClearCore1Click(TObject *Sender)
{
	CPU -> ClearCore();
}
//---------------------------------------------------------------------------


void __fastcall TFI14101::N20KClick(TObject *Sender)
{
	SetCoreSize(20000);
}
//---------------------------------------------------------------------------

void __fastcall TFI14101::N40KClick(TObject *Sender)
{
	SetCoreSize(40000);
}
//---------------------------------------------------------------------------

void __fastcall TFI14101::N60KClick(TObject *Sender)
{
	SetCoreSize(60000);
}
//---------------------------------------------------------------------------

void __fastcall TFI14101::N80KClick(TObject *Sender)
{
	SetCoreSize(80000);
}
//---------------------------------------------------------------------------

void __fastcall TFI14101::N100KClick(TObject *Sender)
{
	SetCoreSize(100000);
}
//---------------------------------------------------------------------------

void TFI14101::SetCoreSize(int size) {

	CPU -> coresize = size;

	N20K -> Checked = false;
	N40K -> Checked = false;
	N60K -> Checked = false;
	N80K -> Checked = false;
	N100K -> Checked = false;

	switch(size) {
		case 20000: N20K -> Checked = true; break;
		case 40000: N40K -> Checked = true; break;
		case 60000: N60K -> Checked = true; break;
		case 80000: N80K -> Checked = true; break;
		case 100000: N100K -> Checked = true; break;
	}
}
void __fastcall TFI14101::InitFileClick(TObject *Sender)
{
	OpenFileDialog -> Filter = "Ini Files (*.ini)|*.ini|All Files (*.*)|*.*";

	if(OpenFileDialog -> Execute()) {
		ProcessInitFile(OpenFileDialog -> FileName.c_str());
	}
}

//  Method to process an initialization file
void TFI14101::ProcessInitFile(String fileName) {
	TFileStream *fd;
	TStreamReader *reader;
	TStringList *tokens;
	wchar_t *line;

	int fileNameToken;
	int unitToken;
	int tokenError;
	int tapeUnitNumber;

	String command;
	String unit;
	String commandFileName;
	String channel;

	T1410Channel *Ch;
	TTapeTAU *TapeTAU;
	TTapeUnit *TapeUnit;
	TCardReader *Reader;


	// if((fd = fopen(filename,"rb")) == NULL) {
	try {
		fd = new TFileStream(fileName.c_str(),fmOpenRead);
		reader = new TStreamReader(fd);
		reader -> OwnStream();

		while (!reader -> EndOfStream) {
			line = reader -> ReadLine().c_str();
			DEBUG("TFI14101: ProcessInitFile: Line: %ls",line);

			// if(line[0] == L'#' || line[0] == L';') {
				//  Comment line.
			// 	continue;
			// }

			tokens = new TStringList();
			tokens -> Delimiter = L' ';
			tokens -> StrictDelimiter = false;
			tokens -> DelimitedText = line;

			// for (int t=0; t < tokens -> Count; ++t) {
			//  	DEBUG("        token: %ls", tokens -> Strings[t].c_str());
			// }

			if(tokens -> Count < 1) {
				delete tokens;
				continue;
			}

			command = (tokens -> Strings[0]).UpperCase();
			unit = "";
			commandFileName = "";
			tokenError = 0;

			if(command == "ATTACH") {
				unitToken = 1;
				fileNameToken = 2;
				if(tokens -> Count < 3) {
					tokenError = 1;
				}
			}
			else if (command == "LOAD") {
				unitToken = 1;
				fileNameToken = 2;
				if(tokens -> Count < 3) {
					tokenError = 1;
				}
			}
			else if (command == "SET") {
				unitToken = 1;
				fileNameToken = 2;  //  Actually, the core size...
				if (tokens -> Count != 3) {
					tokenError = 1;
				}
			}
			else {
				unitToken = -1;
				fileNameToken = -1;
				tokenError = 1;
				DEBUG("        Invalid command token: %ls",command.c_str());
			}

			if(tokenError == 0) {
				if(unitToken > -1) {
					unit = (tokens ->Strings[unitToken]).UpperCase();
				}
				if (fileNameToken > -1) {
					for (int t = fileNameToken; t < tokens -> Count; ++t) {
						commandFileName += (t > fileNameToken ? " " : "");
						commandFileName += tokens -> Strings[t];
					}
				}
			}
			else {
				DEBUG("        Invalid ini file command...");
				delete tokens;
				continue;
			}

			DEBUG("     Command: %ls, Unit: %ls, fileName: %ls",
				command.c_str(), unit.c_str(), commandFileName.c_str());

			if(command == "ATTACH") {
				if(unit == "" || commandFileName == "") {
					DEBUG("        Invalid Attach command.");
					delete tokens;
					continue;
				}
				channel = unit.SubString(1,1);
				if(unit.Length() == 2 && (channel == "1" || channel == "2")) {
					Ch = CPU ->Channel[ channel == "1" ? CHANNEL1 : CHANNEL2];
					tapeUnitNumber = unit.SubString(2,1).ToIntDef(-1);
					if (tapeUnitNumber < 0 || tapeUnitNumber > 9) {
						DEBUG("        Invalid tape unit in ATTACH: %ls",
							unit.c_str());
					}
					else {
						TapeTAU =
							(TTapeTAU*)(Ch -> GetIODevice(TAPE_IO_DEVICE));
						TapeUnit = TapeTAU -> GetUnit(tapeUnitNumber);
						DEBUG("        Mounting file on unit %ls", unit.c_str());
                        TapeUnit ->	Reset();
						TapeUnit -> Unload();   // Return False OK here.
						TapeUnit -> Mount(commandFileName);
						TapeUnit -> LoadRewind();
						TapeUnit -> Start();
						FI729 -> Display();
					}
				}
				else if (unit.Length() == 3 && unit.SubString(3,1) == "1") {
					if(unit == "RD1") {
						Ch = CPU -> Channel[CHANNEL1];
						Reader = (TCardReader*)
							(Ch -> GetIODevice(READER_IO_DEVICE));
						Reader -> DoStop();
                        Reader -> CloseFile();
						Reader -> LoadFile(commandFileName);
						Reader -> SetEOF();
						Reader -> DoStart();
                        FI1402 -> SetReaderReady(true);
						FI1402 -> Display();
					}
					else {
						DEBUG("        Ini file does not support unit %ls",
							unit.c_str());
					}
				}
			}
			else if (command == "LOAD") {
				 // LOAD CORE
				 if(unit == "CORE") {
					 DEBUG("        Loading core from file...");
					 CPU ->LoadCore(commandFileName, true);
				 }
				 else {
					 DEBUG("        Invalid second paramater for LOAD command.");
				 }
			}
			else if (command == "SET") {
				if (unit == "CORESIZE") {

					DEBUG("      Setting Core Size to %ls",
						commandFileName.c_str());

					N20K -> Checked = false;
					N40K -> Checked = false;
					N60K -> Checked = false;
					N80K -> Checked = false;
					N100K -> Checked = false;

					if(commandFileName == "20K") {
						SetCoreSize(20000);
						N20K -> Checked = true;
					}
					else if(commandFileName == "40K") {
						SetCoreSize(40000);
						N40K -> Checked = true;
					}
					else if(commandFileName == "60K") {
						SetCoreSize(60000);
						N60K -> Checked = true;
					}
					else if(commandFileName == "80K") {
						SetCoreSize(80000);
						N80K -> Checked = true;
					}
					else if(commandFileName == "100K") {
						SetCoreSize(10000);
						N100K -> Checked = true;
					}
					else {
						DEBUG("        Invalid core size: %ls",
							commandFileName.c_str());
						N40K -> Checked = true;
						SetCoreSize(DEFAULT_CORE_SIZE);
                    }
				}
				else {
					DEBUG("        Invalid SET option/command.");
                }
			}

			delete tokens;
		}


	} catch (EFOpenError &e) {
		String tmpMsg = L"Unable to open or read initializaton file: (";
		tmpMsg += e.Message;
		tmpMsg += L")";
		Application -> MessageBox(/* L"Unable to open initialization file.", */
			tmpMsg.c_str(),L"Error opening/reading initialization file",MB_OK);
		return;
	}

	delete reader;
}
//---------------------------------------------------------------------------



