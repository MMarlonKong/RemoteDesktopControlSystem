#pragma once

#include <WinSock2.h>
#include <cstdint>
#include "pch.h"
#include "framework.h"

class CServerSocket
{
public:
    static CServerSocket* getInstance() {
        if (m_instance == NULL)
            m_instance = new CServerSocket();
        return m_instance;
    }
    bool InitSocket() {
        
        if (m_sock == -1) return false;

        sockaddr_in serv_adr;
        memset(&serv_adr, 0, sizeof(serv_adr));
        serv_adr.sin_family = AF_INET;
        serv_adr.sin_addr.s_addr = INADDR_ANY;
        serv_adr.sin_port = htons(9527);

        if (bind(m_sock, (sockaddr*)&serv_adr, sizeof(serv_adr)) == -1) return false;

        if (listen(m_sock, 1) == -1) return false;
        
        return true;
    }
    bool AcceptClient() {
        sockaddr_in client_adr;
        int cli_sz = sizeof(client_adr);
        m_client = accept(m_sock, (sockaddr*)&client_adr, &cli_sz);
        if (m_client == -1) return false;
        return true;
    }

    int DealCommand() {
        if (m_client == -1) return false;
        char buffer[1024] = "";
        while (true) {
            int len = recv(m_client, buffer, sizeof(buffer), 0);
            if (len <= 0) {
                return -1;
            }

            // TODO: 处理命令
        }
    }

    bool Send(const char* pData, int nSize) {
        if (m_client == -1) return false;
        return send(m_client, pData, nSize, 0) > 0;
    }
private:
    SOCKET m_client;
    SOCKET m_sock;
    
    CServerSocket() {
        m_client = INVALID_SOCKET;
        if (InitSockEnv() == FALSE) {
            // Note: MB_OK 表示消息框只有一个“确定”按钮：MB_ICONERROR 表示显示错误图标，通常是红色圆圈和白色叉号
            MessageBox(NULL, _T("Can't Initialize socket environment, please check internet setting"), _T("Initialization error!"), MB_OK | MB_ICONERROR);
            exit(0);
        }
        m_sock = socket(PF_INET, SOCK_STREAM, 0);
    };

    CServerSocket(const CServerSocket& ss) {
        m_sock = ss.m_sock;
        m_client = ss.m_client;
    }

    CServerSocket operator=(const CServerSocket& ss) {

    }

    ~CServerSocket() {
        closesocket(this->m_sock);
        WSACleanup();
    };

    BOOL InitSockEnv() {
        //Socket Initialization
        WSADATA data;

        // Note: Windows 要求程序在调用 socket() 等网络函数之前，先初始化 Winsock。
        // MAKEWORD(1,1)表示使用Winsock 1.1。
        if (WSAStartup(MAKEWORD(1, 1), &data) != 0) {
            return FALSE;
        }
        return TRUE;
    }

    static void releaseInstance() {
        if (m_instance != NULL) {
            CServerSocket* tmp = m_instance;
            m_instance = NULL;
            delete tmp;
        }
    }

    static CServerSocket* m_instance;

    class CHelper {
    public:
        CHelper() {
            CServerSocket::getInstance();
        };
        ~CHelper() {
            CServerSocket::releaseInstance();
        };
    };
    static CHelper m_helper;
};
extern CServerSocket server;


