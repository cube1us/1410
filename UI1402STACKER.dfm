object UI1402StackerForm: TUI1402StackerForm
  Left = 0
  Top = 0
  Caption = 'IBM 1402 Stacker'
  ClientHeight = 441
  ClientWidth = 624
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -12
  Font.Name = 'Segoe UI'
  Font.Style = []
  TextHeight = 15
  object stackerClearButton: TButton
    Left = 11
    Top = 392
    Width = 75
    Height = 33
    Caption = 'Clear'
    TabOrder = 0
    OnClick = stackerClearButtonClick
  end
  object stackerSaveButton: TButton
    Left = 537
    Top = 392
    Width = 75
    Height = 33
    Caption = 'Save...'
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'IBM 1410 1403'
    Font.Style = []
    ParentFont = False
    TabOrder = 1
    OnClick = stackerSaveButtonClick
  end
  object stackerRichEdit1: TRichEdit
    Left = 8
    Top = 8
    Width = 608
    Height = 369
    Font.Charset = ANSI_CHARSET
    Font.Color = clWindowText
    Font.Height = -12
    Font.Name = 'IBM 1410 1403'
    Font.Style = []
    Lines.Strings = (
      '')
    ParentFont = False
    ScrollBars = ssBoth
    TabOrder = 2
  end
  object FileSaveDialog1: TFileSaveDialog
    DefaultExtension = ',pch'
    FavoriteLinks = <>
    FileTypes = <
      item
        DisplayName = 'Card File'
        FileMask = '*.pch;*.crd'
      end
      item
        DisplayName = 'All Files'
        FileMask = '*.*'
      end>
    Options = [fdoOverWritePrompt]
    Left = 312
    Top = 392
  end
end
