//---------------------------------------------------------------------------

#include <vcl.h>
#pragma hdrstop

#include "UIHOPPER.h"
#include "UI1402STACKER.h"
//---------------------------------------------------------------------------
#pragma package(smart_init)
#pragma resource "*.dfm"
TUI1402StackerForm *UI1402StackerForm;
//---------------------------------------------------------------------------
__fastcall TUI1402StackerForm::TUI1402StackerForm(TComponent* Owner)
	: TForm(Owner)
{
    hopper = NULL;
}
//---------------------------------------------------------------------------

//  TODO:  This probably could be combined with UIHOPPER

//  Method to set the hopper

void TUI1402StackerForm::setHopper(THopper *hopper) {
    this -> hopper = hopper;
}

//  Method to display/update the form

void TUI1402StackerForm::Display() {
	assert(hopper != NULL);
    stackerRichEdit1 -> Lines -> Assign(hopper -> getCardList());
}
void __fastcall TUI1402StackerForm::stackerClearButtonClick(TObject *Sender)
{
	if(hopper -> getCardList() != NULL) {
		hopper -> getCardList() -> Clear();
	}

	hopper ->resetCount();
    Display();

}
//---------------------------------------------------------------------------

void __fastcall TUI1402StackerForm::stackerSaveButtonClick(TObject *Sender)
{
	assert(hopper != NULL && hopper -> getCardList() != NULL);

	if(FileSaveDialog1 -> Execute()) {
		hopper -> getCardList() -> SaveToFile(FileSaveDialog1 -> FileName);
    }

}
//---------------------------------------------------------------------------

