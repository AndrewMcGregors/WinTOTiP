 /*
 ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 +                                                                  +
 +                                                                  +
 + WinTOTiP 	A simple Time-based One Time Passwords generator.   +
 +                                                                  +
 +                                                                  +
 +              This file is part of the WinTOTiP distribution.     +
 +                                                                  +
 +                                                                  +
 +                                                                  +
 +                                                                  +  
 + Author:  Andrew McGregor, <andrew.drunkyduck@gmail.com>          +
 +                                                                  +
 +          Copyright 2026 Andrew McGregor.                         +
 +                                                                  +
 +                                                                  +
 +                                                                  +
 +                                                                  +  
 +  This program is free software; you can redistribute it          +
 +  and/or modify it under the terms of the GNU General Public      +
 +  License as published by the Free Software Foundation;           +
 +  either version 2 of the License, or any later version.          +
 +                                                                  +
 +  This program is distributed in the hope that it will be useful  +
 +  but WITHOUT ANY WARRANTY; without even the implied warranty of  +
 +  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the   +
 +  GNU General Public License for more details.                    +
 +                                                                  +
 +  You should have received a copy of the GNU General Public       +
 +  License along with this program; if not, write to the Free      +
 +  Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139,   +
 +  USA.                                                            +
 +                                                                  +
 +                                                                  +
 ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
 */

#include <windows.h>
#include <windowsx.h>

#include <commctrl.h>
#include <commdlg.h>
#include <process.h>

#ifndef PROGRESS_CLASS
#define PROGRESS_CLASS L"msctls_progress32"
#endif

#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN64
#include <wtypesbase.h>
#endif

#include "resource.h"

#include "WinTOTiPBackground.h"

#include "totp.h"



int overlapped_style = WS_OVERLAPPEDWINDOW &~WS_SIZEBOX &~WS_MAXIMIZEBOX &~WS_SYSMENU;


int dimFont = 18;

const char g_szClassName[] = "myWindowClass";

HFONT hFont;
HMENU menu;

char totp_msg[64];


int totpMax = 8;

int pause = 0;

char secret_key[64] = "ASDFGHJK";





int WinTOTiP()
{
	char code[7];
	char s[64];
	SYSTEMTIME st = {0};

    	get_2fa_code(secret_key, code);

    	//GetSystemTime(&st);  
    	GetLocalTime(&st);

	//sprintf(s, "%02d/%02d/%04d %02d:%02d:%02d\n", st.wDay,st.wMonth, st.wYear, st.wHour, st.wMinute, st.wSecond);
	sprintf(s, "%02d:%02d:%02d\n", st.wHour, st.wMinute, st.wSecond);

	sprintf(totp_msg, "Totp %s at ", code);
	strcat(totp_msg, s);

	return 0;
}



int GetTotpTime()
{
	SYSTEMTIME st = {0};

	GetLocalTime(&st);
	int i = (st.wSecond < 30 ? st.wSecond :  st.wSecond - 30);

	return i;
}


// Step 4: the Window Procedure
LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch(msg)
    {

	case WM_CREATE:
	{
        	HWND  hStatus, hEditSkey, hTimeMsg, hListboxTotp;
		HWND  hProgBar30sec;


    		hFont = CreateFont(0,dimFont,0,0,0,0,0,0,0,0,0,0,0,TEXT("Courier New"));

		hEditSkey = CreateWindowEx(
				WS_EX_CLIENTEDGE,
				WC_EDIT, 				/* Classname */
				"" ,					/* No name */
				WS_CHILD | WS_VISIBLE,			/* Style */
				30, 20, 470, 30,			/* Position */
				hwnd, 					/* child to hwnd */
				(HMENU)IDC_SECRET_KEY,
				//NULL,
				GetModuleHandle(NULL),			/* Instance handle */
				NULL);

        	SendMessage(hEditSkey, WM_SETFONT, (WPARAM)hFont, 0);
		SendMessage(hEditSkey, WM_SETTEXT, 0, (LPARAM)(LPCSTR)"Please type here your key");

		hListboxTotp = CreateWindowEx(
				WS_EX_CLIENTEDGE,
				WC_LISTBOX, 				/* Classname */
				"" ,					/* No name */
				WS_CHILD | WS_VISIBLE | WS_VSCROLL,	/* Style */
				30, 70, 470, 225,			/* Position */
				hwnd, 					/* child to hwnd */
				(HMENU)IDC_LISTBOX_TOTP,
				//NULL,
				GetModuleHandle(NULL),			/* Instance handle */
				NULL);

        	SendMessage( hListboxTotp, WM_SETFONT, (WPARAM)hFont, 0);
		SendMessage( hListboxTotp, LB_RESETCONTENT, 0, 0);
		//EnableWindow(hListboxTotp, 0);

		hProgBar30sec = CreateWindowEx( WS_EX_CLIENTEDGE,
				PROGRESS_CLASS, 			/* Classname */
				"" ,					/* No name */
				WS_CHILD | WS_VISIBLE | PBS_SMOOTH,	/* Style */
				30, 325, 390, 15,			/* Position */
				hwnd, 					/* child to hwnd */
				(HMENU)IDC_PBAR_30SEC,
				//NULL,
				GetModuleHandle(NULL),			/* Instance handle */
				NULL);

		SendMessage(hProgBar30sec, PBM_SETRANGE, 0, MAKELPARAM(0,29));
        	SendMessage(hProgBar30sec, PBM_SETPOS, (WPARAM)(INT)0, 0);

		hTimeMsg = CreateWindowEx(
				WS_EX_CLIENTEDGE,
				WC_EDIT, 				/* Classname */
				"" ,					/* No name */
				WS_CHILD | WS_VISIBLE,			/* Style */
				455, 320, 45, 30,			/* Position */
				hwnd, 					/* child to hwnd */
				(HMENU)IDC_TIME_LEFT,
				//NULL,
				GetModuleHandle(NULL),			/* Instance handle */
				NULL);

        	SendMessage(hTimeMsg, WM_SETFONT, (WPARAM)hFont, 0);
		//EnableWindow(hTimeMsg, 0);

		hStatus = CreateWindowEx( WS_EX_CLIENTEDGE,
				STATUSCLASSNAME, 			/* Classname */
				"" ,					/* No name */
				WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP,	/* Style */
				0, 0, 0, 0,				/* size & pos */
				hwnd, 					/* child to hwnd */
				(HMENU)IDC_STATUS,
				//NULL,
				GetModuleHandle(NULL),			/* Instance handle */
				NULL);

		int statuswidhts[] = {160, -1};

		SendMessage(hStatus, SB_SETPARTS, sizeof(statuswidhts)/sizeof(int), (LPARAM)statuswidhts);
		SendMessage(hStatus, SB_SETTEXT, 0, (LPARAM)(LPCSTR)"  Release 1.0   32 bit");
		SendMessage(hStatus, SB_SETTEXT, 1, (LPARAM)(LPCSTR)"  2026  AndrewMcGregor");
		SendMessage(hListboxTotp, LB_ADDSTRING, 0, (LPARAM)(LPCSTR)"WinTOTiP started.");

		if (SetTimer(hwnd, ID_TIMER, 1000, NULL) == 0)
			SendMessage(hListboxTotp, LB_ADDSTRING, 0, (LPARAM)(LPCSTR)"SetTimer failed!");

		WinTOTiP();
		SendMessage(hListboxTotp, LB_ADDSTRING, 0, (LPARAM)(LPCSTR)totp_msg);

    	}
        break;


	case WM_TIMER:
	{
   		if (!pause)
	        {

			HWND h = GetDlgItem(hwnd, IDC_PBAR_30SEC);
			int  i = GetTotpTime();

			if ((i >= 0) && (i <= 30))
			     SendMessage(h, PBM_SETPOS, (WPARAM)(INT)(i-0), 0);

			h = GetDlgItem(hwnd, IDC_TIME_LEFT);

			if ((i >= 0) && (i <= 30))
			{
				char t[4];
				sprintf(t, "%02i", 30-i-0);
				SendMessage(h, WM_SETTEXT, 0, (LPARAM)(LPCSTR)t);
			}

			if (i == 0)
			{

				char key[64];

				h = GetDlgItem(hwnd, IDC_SECRET_KEY);
				SendMessage(h, WM_GETTEXT, 255, (LPARAM)key);

				if (strlen(key) >= 8)
					strcpy(secret_key, key);

				h = GetDlgItem(hwnd, IDC_LISTBOX_TOTP);

				totpMax--;
				if (!totpMax)
				{
					SendMessage(h, LB_RESETCONTENT, 0, 0);
					totpMax = 9;
				}

				WinTOTiP();

				SendMessage(h, LB_ADDSTRING, 0, (LPARAM)(LPCSTR)totp_msg);

			}
    		}
    	}
        break;


	case WM_COMMAND:


                switch (LOWORD(wParam))
                {

                        case IDM_PAUSE:
	                {
				if (pause)
					pause = 0;
				else	pause = 1;
				
                		CheckMenuItem(menu, IDM_PAUSE, (pause ==1) ? MF_CHECKED : MF_UNCHECKED);
			}
                        break;



                        case IDM_EXIT:
                        	PostMessage(hwnd, WM_CLOSE, 0, 0);
                        break;
    		}
        break;


        case WM_CLOSE:
		DestroyWindow(hwnd);
        break;


        case WM_DESTROY:
		KillTimer(hwnd, ID_TIMER);
		DeleteObject(hFont);
		PostQuitMessage(0);
        break;

        default:
		return DefWindowProc(hwnd, msg, wParam, lParam);
    }
    return 0;
}




int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    WNDCLASSEX wc;
    HWND hwnd;
    MSG Msg;


    //Step 1: Registering the Window Class
    wc.cbSize        = sizeof(WNDCLASSEX);
    wc.style         = 0;
    wc.lpfnWndProc   = WndProc;
    wc.cbClsExtra    = 0;
    wc.cbWndExtra    = 0;
    wc.hInstance     = hInstance;
    wc.hIcon         = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)load_bkground("WinTOTiP.bmp");
    wc.lpszMenuName  = NULL;
    wc.lpszClassName = g_szClassName;
    wc.hIconSm       = LoadIcon(NULL, IDI_APPLICATION);

    if(!RegisterClassEx(&wc))
    {
        MessageBox(NULL, "Window Registration Failed!", "Error!", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    menu = LoadMenu(hInstance, TEXT("MainMenu"));


    // Step 2: Creating the Window
    hwnd = CreateWindowEx(
        		WS_EX_CLIENTEDGE,
        		g_szClassName,			/* Classname */
        		"WinTOTiP",			/* Windows title */
        		overlapped_style,		/* Window setting */
        		CW_USEDEFAULT, CW_USEDEFAULT,	/* Windows position */
			540, 450,			/* Windows size */
        		HWND_DESKTOP,          		/* Window is child to desktop */
			menu,				/* Windows menu */
			hInstance,           		/* Program Instance handler */
			NULL);

    if (hwnd == NULL)
    {
        MessageBox(NULL, "Window Creation Failed!", "Error!", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);


    // Step 3: The Message Loop
    while(GetMessage(&Msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&Msg);
        DispatchMessage(&Msg);
    }

    UnregisterClass(g_szClassName, hInstance);

    return Msg.wParam;
}









