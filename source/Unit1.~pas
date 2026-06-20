unit Unit1;

interface

uses
  Windows, Messages, SysUtils, Variants, Classes, Graphics, Controls, Forms,
  Dialogs, TeeGDIPlus, CPort, Menus, StdCtrls, ExtCtrls, TeeProcs,
  TeEngine, Chart, Series, Buttons, StrUtils;

type
  TForm1 = class(TForm)
    Chart1: TChart;
    Label1: TLabel;
    MainMenu1: TMainMenu;
    File1: TMenuItem;
    Help1: TMenuItem;
    Gekp1: TMenuItem;
    Close1: TMenuItem;
    OpenPort1: TMenuItem;
    Close2: TMenuItem;
    Close3: TMenuItem;
    ComPort1: TComPort;
    startbutton: TSpeedButton;
    Series1: TFastLineSeries;
    Label2: TLabel;
    Label3: TLabel;
    Label4: TLabel;
    Label5: TLabel;
    Label6: TLabel;
    About1: TMenuItem;
    procedure Close3Click(Sender: TObject);
    procedure delay(lama:longint);
    procedure OpenPort1Click(Sender: TObject);
    procedure startbuttonClick(Sender: TObject);
    procedure About1Click(Sender: TObject);
  private
    { Private declarations }
  public
    { Public declarations }
  end;

var
  Form1: TForm1;
  celsius,volt:real;
implementation

{$R *.dfm}

procedure TFORM1.delay(lama:longint);
var
  ref:longint;
begin
  ref:=gettickcount;
  repeat application.processmessages;
  until ((gettickcount-ref)>=lama);
end;

procedure TForm1.Close3Click(Sender: TObject);
begin
  if Comport1.Connected then comport1.Connected:=False;
    application.Terminate;
  //close;
end;

procedure TForm1.OpenPort1Click(Sender: TObject);
begin
  comport1.ShowSetupDialog;
end;

procedure TForm1.startbuttonClick(Sender: TObject);
var
  i:integer;
  cek,str:string;
begin
  if startbutton.Caption='Start' then
  begin
    startbutton.Caption:='Stop';
    comport1.Connected:=True;
    comport1.Open;
    series1.clear;
    i:=0;
    chart1.Axes.Bottom.Maximum:=100;
    chart1.Axes.Left.Minimum:=0;
    chart1.Axes.Left.Maximum:=60;
    repeat
      repeat
        comport1.ReadStr(cek,1);
        if cek <> 'a' then str := str+cek;
        delay(1);
      until cek ='a';
      label1.Caption := str;
      celsius:=strtofloat(str);
      volt := (celsius-30)*0.01*25;
      //formatfloat('0.00, volt);
      label4.Caption := floattostrF(volt,ffFixed, 16, 2);
      series1.AddXY(i,celsius);
      if i = 100 then
      begin
        i := 0;
        series1.Clear;
      end
      else i:=i+1;
      str := '';
      delay(1000);
    until (startbutton.Caption='Start');
  end
  else if startbutton.Caption='Stop' then begin
    startbutton.Caption:='Start';
    comport1.Connected:=False;
  end;
end;

procedure TForm1.About1Click(Sender: TObject);
begin
  showmessage('Designed by Steven Seaver (c) 2018.');
end;

end.
