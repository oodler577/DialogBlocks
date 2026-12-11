#include <windows.h>
#include <shellapi.h>

BOOL ExecuteCommand(char* cmd, BOOL sync);
int ParseCommandline();

char** argv = NULL;

int WINAPI WinMain (HINSTANCE hInstance, HINSTANCE hPrevInstance,
                    PSTR szCmdParam, int iCmdShow)
{
    int i, argc;

    argc = ParseCommandline( );

    for( i= 1; i < argc; i++ )
    {
        BOOL sync;
        sync = (i < (argc-1));
        if (!ExecuteCommand(argv[i], sync))
            break;
    }

    return TRUE;
}

BOOL ExecuteCommand(char* cmd, BOOL sync)
{
    char* params = "";

    /* Split command and paramaters using + character as the delimiter */
    int paramStartPos = -1;

    int i;
    for (i = 0; i < strlen(cmd); i++)
    {
        if (cmd[i] == '+')
        {
            cmd[i] = ' ';
            if (paramStartPos == -1)
            {
                paramStartPos = i+1;
            }
        }
    }

    if (paramStartPos != -1)
    {
        params = & cmd[paramStartPos];
        cmd[paramStartPos-1] = 0;
    }

    SHELLEXECUTEINFO ShExecInfo = {0};
    ShExecInfo.cbSize = sizeof(SHELLEXECUTEINFO);
    ShExecInfo.fMask = SEE_MASK_NOCLOSEPROCESS;
    ShExecInfo.hwnd = NULL;
    ShExecInfo.lpVerb = NULL;
    ShExecInfo.lpFile = cmd;
    ShExecInfo.lpParameters = params;
    ShExecInfo.lpDirectory = NULL;
    ShExecInfo.nShow = SW_SHOW;
    ShExecInfo.hInstApp = NULL;
    ShellExecuteEx(&ShExecInfo);
    if (sync)
        WaitForSingleObject(ShExecInfo.hProcess,INFINITE);

    return TRUE;
}

int ParseCommandline()
{
    int    argc, BuffSize, i;
    WCHAR  *wcCommandLine;
    LPWSTR *argw;

    // Get a WCHAR version of the parsed commande line
    wcCommandLine = GetCommandLineW();
    argw = CommandLineToArgvW( wcCommandLine, &argc);

    // Create the first dimension of the double array
    argv = (char **)GlobalAlloc( LPTR, argc + 1 );

    // convert each line of wcCommandeLine to MultiByte and place them
    // to the argv[] array
    for( i=0; i < argc; i++)
    {
        BuffSize = WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, argw[i], -1, NULL, 0, NULL, NULL );
        argv[i] = (char *)GlobalAlloc( LPTR, BuffSize );
        WideCharToMultiByte( CP_ACP, WC_COMPOSITECHECK, argw[i], BuffSize * sizeof( WCHAR ) ,argv[i], BuffSize, NULL, NULL );
    }

    // return the number of argument
    return argc;
}