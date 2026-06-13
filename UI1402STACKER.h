//---------------------------------------------------------------------------

#ifndef UI1402STACKERH
#define UI1402STACKERH
//---------------------------------------------------------------------------
#include <System.Classes.hpp>
#include <Vcl.Controls.hpp>
#include <Vcl.StdCtrls.hpp>
#include <Vcl.Forms.hpp>
#include <Vcl.ComCtrls.hpp>
#include <Vcl.Dialogs.hpp>
#include <Vcl.FileCtrl.hpp>
//---------------------------------------------------------------------------
class TUI1402StackerForm : public TForm
{
__published:	// IDE-managed Components
	TButton *stackerClearButton;
	TButton *stackerSaveButton;
	TRichEdit *stackerRichEdit1;
	TFileSaveDialog *FileSaveDialog1;
	void __fastcall stackerClearButtonClick(TObject *Sender);
	void __fastcall stackerSaveButtonClick(TObject *Sender);
private:	// User declarations

	THopper *hopper;

public:		// User declarations
	__fastcall TUI1402StackerForm(TComponent* Owner);
	void setHopper(THopper *hopper);
    void Display();
};
//---------------------------------------------------------------------------
extern PACKAGE TUI1402StackerForm *UI1402StackerForm;
//---------------------------------------------------------------------------
#endif
