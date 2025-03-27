#include <windows.h>
#include "nwpdlg.h"
#include "resource.h"

class main_dialog : public vsite::nwp::dialog 
{
public:
	POINT pt;
protected:
	int idd() const override
	{ 
		return IDD_DIALOG1; 
	}
	bool on_init_dialog() override
	{
		set_int(IDC_EDIT1, pt.x);
		set_int(IDC_EDIT2, pt.y);
		return true;
	}
	bool on_ok() override
	{
		try {
			pt.x = get_int(IDC_EDIT1);
			pt.y = get_int(IDC_EDIT2);
		}
		catch (...) {
			return false;
		}
		return true;
	}
	void on_cancel() override { }
	bool on_command(int id, int code) override { return false; }
};

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int)
{
	main_dialog dlg;

	GetCursorPos(&dlg.pt);
	if(dlg.do_modal(instance, 0) == IDOK)
	{
		SetCursorPos(dlg.pt.x, dlg.pt.y);
	}
	return 0;
}
