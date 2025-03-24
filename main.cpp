#include <windows.h>
#include "nwpdlg.h"
#include "resource.h"
#include "exception"

class main_dialog : public vsite::nwp::dialog 
{
public:
	POINT mouse_position;
protected:
	int idd() const override
	{ 
		return IDD_DIALOG1; 
	}
	bool on_init_dialog() override
	{
		set_int(IDC_EDIT1, mouse_position.x);
		set_int(IDC_EDIT2, mouse_position.y);
		return true;
	}
	bool on_ok() override
	{
		try {
			mouse_position.x = get_int(IDC_EDIT1);
			mouse_position.y = get_int(IDC_EDIT2);
		}
		catch (std::exception) {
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
	GetCursorPos(&dlg.mouse_position);
	if(dlg.do_modal(instance, 0) == IDOK)
	{
		SetCursorPos(dlg.mouse_position.x, dlg.mouse_position.y);
	}
	return 0;
}
