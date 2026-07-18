// RemoteDesktopControlSystem.cpp
// 此文件包含 main 函数，程序执行将在此处开始并结束。

#include "pch.h"
#include "framework.h"
#include "RemoteDesktopControlSystem.h"
#include "ServerSocket.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// 唯一的 MFC 应用程序对象
CWinApp theApp;

int main()
{
    int nRetCode = 0;

    HMODULE hModule = ::GetModuleHandle(nullptr);

    if (hModule == nullptr)
    {
        wprintf(L"错误：GetModuleHandle 失败\n");
        return 1;
    }

    // 初始化 MFC
    if (!AfxWinInit(
        hModule,
        nullptr,
        ::GetCommandLine(),
        0
    ))
    {
        wprintf(L"错误：MFC 初始化失败\n");
        return 1;
    }

    // 网络初始化、socket、bind 和 listen
    // 都由 CServerSocket 负责
    if (!server.InitSocket(9527))
    {
        wprintf(
            L"错误：服务器初始化失败，Winsock 错误码：%d\n",
            WSAGetLastError()
        );

        nRetCode = 1;
    }
    else
    {
        printf("Server started successfully.\n");
        printf("Listening address: 127.0.0.1\n");
        printf("Listening port: 9527\n");
        printf("Waiting for a client connection...\n");
        fflush(stdout);

        if (!server.AcceptClient())
        {
            printf(
                "Failed to accept client. Winsock error: %d\n",
                WSAGetLastError()
            );

            nRetCode = 1;
        }
        else
        {
            printf("Client connected successfully.\n");
            printf("Waiting for client data...\n");
            fflush(stdout);

            while (true)
            {
                int result = server.DealCommand();

                if (result > 0)
                {
                    // 已收到数据并返回给客户端，继续等待
                    continue;
                }

                if (result == 0)
                {
                    printf("Client disconnected normally.\n");
                }
                else
                {
                    printf(
                        "Network error. Winsock error: %d\n",
                        WSAGetLastError()
                    );
                }

                fflush(stdout);
                break;
            }

            server.CloseClient();
        }
    }

    return nRetCode;
}