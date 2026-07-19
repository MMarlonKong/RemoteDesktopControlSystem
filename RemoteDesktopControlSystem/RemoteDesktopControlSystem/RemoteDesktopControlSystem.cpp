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
        printf("GetModuleHandle failed.\n");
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
        printf("MFC initialization failed.\n");
        return 1;
    }

    // 获取唯一的服务器对象
    CServerSocket& server =
        CServerSocket::GetInstance();

    // 初始化 Winsock、创建套接字、绑定并监听
    if (!server.InitSocket(9527))
    {
        printf(
            "Server initialization failed. Winsock error: %d\n",
            WSAGetLastError()
        );

        return 1;
    }

    printf("Server started successfully.\n");
    printf("Listening address: 127.0.0.1\n");
    printf("Listening port: 9527\n");
    fflush(stdout);

    // 外层循环：依次接受新的客户端
    while (true)
    {
        printf("Waiting for a client connection...\n");
        fflush(stdout);

        // 此处会阻塞，直到客户端连接
        if (!server.AcceptClient())
        {
            printf(
                "Failed to accept client. Winsock error: %d\n",
                WSAGetLastError()
            );

            nRetCode = 1;
            break;
        }

        printf("Client connected successfully.\n");
        printf("Waiting for client data...\n");
        fflush(stdout);

        // 内层循环：处理当前客户端发送的数据
        while (true)
        {
            int result = server.DealCommand();

            if (result > 0)
            {
                // 当前客户端发送了数据，继续等待下一段数据
                continue;
            }

            if (result == 0)
            {
                printf("Client disconnected normally.\n");
            }
            else
            {
                printf(
                    "Client connection error. Winsock error: %d\n",
                    WSAGetLastError()
                );
            }

            fflush(stdout);
            break;
        }

        // 释放当前客户端
        server.CloseClient();

        printf("Client connection closed.\n");
        fflush(stdout);

        // 回到外层循环，再次执行 AcceptClient()
    }

    return nRetCode;
}