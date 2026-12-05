#include "HTTPTransfer.h"
#include "SexierAppBase.h"
#ifdef _WIN32
#include <process.h>
#include <winsock.h>
#else
#include <sys/socket.h>
#include <netdb.h>
#include <poll.h>
#include <fcntl.h>
#include <unistd.h>
#include <cerrno>
#include <charconv>
#include <chrono>
#include <memory>
#endif

using namespace Sexier;

static int gCurTransferId = 1;

HTTPTransfer::HTTPTransfer()
{
	mTransferId = gCurTransferId++;
	mResult = RESULT_NOT_STARTED;
	mContentLength = 0;
	mDemoLastKnownResult = mResult;
	mThreadRunning = false;
	mTransferPending = false;
	mExiting = false;
	mAborted = false;
	mSocket = -1;
}

HTTPTransfer::~HTTPTransfer()
{
	Abort();
#ifndef _WIN32
	if (mWorker.joinable()) mWorker.join();
#else
	while (mThreadRunning)
	{		
		Sleep(20);
	}
#endif
}

std::string HTTPTransfer::GetAbsURL(const std::string& theBaseURL, const std::string& theRelURL)
{
	std::string aURL;

	if (theRelURL.substr(0, 7).compare("http://") == 0)
	{
		aURL = theRelURL;
	}
	else if (theRelURL.substr(0, 1).compare("/") == 0)
	{
		int aFirstSlashPos = theBaseURL.find('/', 7);
		if (aFirstSlashPos != -1)
		{
			aURL = theBaseURL.substr(0, aFirstSlashPos) + theRelURL;
		}
		else
		{
			aURL = theBaseURL + theRelURL;
		}
	}
	else
	{
		int aLastSlashPos = theBaseURL.rfind('/');
		if (aLastSlashPos >= 7)
		{
			aURL = theBaseURL.substr(0, aLastSlashPos+1) + theRelURL;
		}
		else
		{
			aURL = theBaseURL + "/" + theRelURL;
		}
	}

	return aURL;
}

void HTTPTransfer::Fail(int theResult)
{	
	mResult = theResult;
	mExiting = true;
}

#ifdef _WIN32
bool HTTPTransfer::SocketWait(bool checkRead, bool checkWrite)
{
	while (!mExiting)
	{
		fd_set aReadSet;
		fd_set aWriteSet;
		fd_set anExceptSet;

		FD_ZERO(&aReadSet);
		FD_ZERO(&aWriteSet);
		FD_ZERO(&anExceptSet);

		if (checkRead)
			FD_SET(mSocket, &aReadSet);

		if (checkWrite)
			FD_SET(mSocket, &aWriteSet);

		FD_SET(mSocket, &anExceptSet);

		                    
		int aReadTime = 100;

		TIMEVAL aTimeout;
		aTimeout.tv_sec = aReadTime/1000;
		aTimeout.tv_usec = (aReadTime%1000)*1000;

		int aVal = select(FD_SETSIZE, &aReadSet, &aWriteSet, &anExceptSet, &aTimeout);
		
		if (aVal == SOCKET_ERROR)
		{
			Fail(RESULT_SOCKET_ERROR);
			return false;
		}

		if (FD_ISSET(mSocket, &anExceptSet))
		{
			Fail(RESULT_SOCKET_ERROR);
			return false;
		}

		if (FD_ISSET(mSocket, &aReadSet))
			return true;

		if (FD_ISSET(mSocket, &aWriteSet))
			return true;	
	}

	                       
	return true;
}

void HTTPTransfer::GetThreadProc()
{
	WSADATA aDat;
	WSAStartup(MAKEWORD(1,1),&aDat);
	
	mSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (mSocket == 0)	
		Fail(RESULT_SOCKET_ERROR);

	                   
	ulong anIoctlVal = 1;
	ioctlsocket(mSocket, FIONBIO, &anIoctlVal);

	if (!mExiting)
	{
		unsigned long anAddr = inet_addr(mHost.c_str());
		if (anAddr == INADDR_NONE)
		{		
			HOSTENT *aHostEnt = gethostbyname(mHost.c_str());
			if (aHostEnt != NULL) 
				memcpy(&anAddr, aHostEnt->h_addr_list[0], 4);
		}

		if (anAddr == INADDR_NONE)
		{
			Fail(RESULT_INVALID_ADDR);
		}
		else 
		{
			SOCKADDR_IN aSockAddrIn;		
			memset((char*) &aSockAddrIn, 0, sizeof(aSockAddrIn));
			aSockAddrIn.sin_family      = AF_INET;
			aSockAddrIn.sin_addr.s_addr = anAddr;
			aSockAddrIn.sin_port        = htons(mPort);
			
			if (::connect(mSocket, (sockaddr*) &aSockAddrIn, sizeof(SOCKADDR_IN)) != 0)
			{
				if (WSAGetLastError() != WSAEWOULDBLOCK)
					Fail(RESULT_CONNECT_FAIL);

				                                                          
				if (!SocketWait(false, true))
					Fail(RESULT_CONNECT_FAIL);
			}		

			while ((mSendStr.length() > 0) && (!mExiting))
			{
				SocketWait(false, true);
				int aResult = send(mSocket, mSendStr.c_str(), mSendStr.length(), 0);

				if (aResult > 0)
				{
					mSendStr = mSendStr.substr(aResult);
				}
				else 
				{
					int anError = WSAGetLastError();					
					Fail(RESULT_DISCONNECTED);
				}
			}			

			bool chunked = false;
			bool gotHeader = false;
			int aPos = 0;
			int aLastPos = 0;
			int aChunkLengthLeft = 0; 
			int aContentLengthLeft = 0;
			std::string aRecvStr;

			while (!mExiting)
			{
				                                                                      
				                
				if (aLastPos == aPos)
				{
					char aBuffer[257];
					SocketWait(true, false);					
					int aResult = recv(mSocket, aBuffer, 256, 0);
					if (aResult > 0)
					{
						aRecvStr.insert(aRecvStr.end(), aBuffer, aBuffer+aResult);

						aBuffer[aResult] = 0;						
					}
					else
					{
						int anError = WSAGetLastError();						
						break;
					}
				}				

				aLastPos = aPos;

				if (!gotHeader)
				{
					                          
					int anEndLPos = aRecvStr.find("\r\n", aPos);
					if (anEndLPos == -1)
						continue;                                  
					std::string aLine = aRecvStr.substr(aPos, anEndLPos-aPos);
					aPos = anEndLPos+2;

					if (aLine.substr(0, 7) == "HTTP/1.")
					{
						std::string aResult = aLine.substr(9, 3);
						if (aResult == "404")
						{
							Fail(RESULT_NOT_FOUND);
						}
						else if (aResult != "200")
						{
							Fail(RESULT_HTTP_ERROR);
						}
					}

					if (aLine == "Transfer-Encoding: chunked")
					{
						chunked = true;
					}

					const char* aCheckStr = "Transfer-Encoding: ";
					if (strncmp(aLine.c_str(), aCheckStr, strlen(aCheckStr)) == 0)
					{
						if (strcmp(aLine.c_str() + strlen(aCheckStr), "identity") != 0)
							chunked = true;
					}

					aCheckStr = "Content-Length: ";
					if (strncmp(aLine.c_str(), aCheckStr, strlen(aCheckStr)) == 0)
					{
						aContentLengthLeft = atoi(aLine.c_str() + strlen(aCheckStr));
						mContentLength = aContentLengthLeft;
					}

					                                              
					if (aLine.length() == 0)
						gotHeader = true;
				}
				else
				{
					if (chunked)
					{
						                                                      
						if (aChunkLengthLeft == 0)
						{
							                   
							int anEndLPos = aRecvStr.find("\r\n", aPos);
							if (anEndLPos == -1)
								continue;                                  

							std::string aLine = aRecvStr.substr(aPos, anEndLPos-aPos);
							if (!StringToInt("0x" + Trim(aLine), &aChunkLengthLeft))
								break;                                    
							if (aChunkLengthLeft == 0)
								break;                                                 
														
							aPos = anEndLPos+2;
						}

						              
						int aCopyLen = pvz_min(aChunkLengthLeft, (int)aRecvStr.length() - aPos);
						if (aCopyLen > 0)
						{
							mContent += aRecvStr.substr(aPos, aCopyLen);
							aPos += aCopyLen;
							aChunkLengthLeft -= aCopyLen;

							                                                      
							if (aChunkLengthLeft == 0)
								aPos += 2;
						}
					}
					else
					{
						if (aContentLengthLeft > 0)
						{
							int aCopyLen = pvz_min(aContentLengthLeft, (int)aRecvStr.length() - aPos);
							mContent += aRecvStr.substr(aPos, aCopyLen);
							aPos += aCopyLen;
							aContentLengthLeft -= aCopyLen;
							if (aContentLengthLeft == 0)
							{
								                                        
								break;
							}
						}
						else
						{
							                                                        
							int aCopyLen = aRecvStr.length() - aPos;
							mContent += aRecvStr.substr(aPos, aCopyLen);
							aPos += aCopyLen;
						}
					}
				}
			}			
		}
	}

	closesocket(mSocket);
	mSocket = NULL;
	WSACleanup();

	if (mAborted)
		Fail(RESULT_ABORTED);
	else if (mResult == RESULT_NOT_COMPLETED)
		mResult = RESULT_DONE;

	mThreadRunning = false;
	mTransferPending = false;
}

#else
bool HTTPTransfer::SocketWait(bool read, bool write)
{
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(30);
    while (!mExiting && std::chrono::steady_clock::now() < deadline) {
        pollfd p{mSocket, static_cast<short>((read ? POLLIN : 0) | (write ? POLLOUT : 0)), 0};
        int n = poll(&p, 1, 100);
        if (n > 0) return !(p.revents & POLLNVAL);
        if (n < 0 && errno != EINTR) return false;
    }
    return false;
}

static int LinuxDecodeHttp(const std::string& wire, std::string& body, int& length)
{
    using H = HTTPTransfer;
    auto end = wire.find("\r\n\r\n");
    auto first = wire.find("\r\n");
    if (end == std::string::npos || first == std::string::npos || wire.compare(0,7,"HTTP/1.") != 0 || first < 12) return H::RESULT_HTTP_ERROR;
    auto status = wire.substr(9,3);
    if (status == "404") return H::RESULT_NOT_FOUND;
    if (status != "200") return H::RESULT_HTTP_ERROR;
    bool chunked = false, known = false;
    size_t expected = 0;
    for (size_t at = first+2; at < end;) {
        auto next = wire.find("\r\n",at);
        auto line = wire.substr(at,next-at);
        auto colon = line.find(':');
        if (colon == std::string::npos) return H::RESULT_HTTP_ERROR;
        auto name = line.substr(0,colon), value = Trim(line.substr(colon+1));
        for (auto& c : name) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        for (auto& c : value) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        if (name == "content-length") {
            size_t parsed = 0;
            auto r = std::from_chars(value.data(),value.data()+value.size(),parsed);
            if (r.ec != std::errc{} || r.ptr != value.data()+value.size() || (known && expected != parsed)) return H::RESULT_HTTP_ERROR;
            known = true; expected = parsed;
        } else if (name == "transfer-encoding") {
            if (value == "chunked") chunked = true;
            else if (value != "identity") return H::RESULT_HTTP_ERROR;
        }
        at = next+2;
    }
    size_t at = end+4;
    if (chunked) {
        while (true) {
            auto next = wire.find("\r\n",at);
            if (next == std::string::npos) return H::RESULT_DISCONNECTED;
            auto token = wire.substr(at,next-at);
            token = token.substr(0,token.find(';'));
            size_t count = 0;
            auto r = std::from_chars(token.data(),token.data()+token.size(),count,16);
            if (r.ec != std::errc{} || r.ptr != token.data()+token.size()) return H::RESULT_HTTP_ERROR;
            at = next+2;
            if (!count) {
                if (wire.compare(at,2,"\r\n") != 0 && wire.find("\r\n\r\n",at) == std::string::npos) return H::RESULT_DISCONNECTED;
                break;
            }
            if (count > wire.size()-at || wire.size()-at-count < 2) return H::RESULT_DISCONNECTED;
            if (wire.compare(at+count,2,"\r\n") != 0) return H::RESULT_HTTP_ERROR;
            body.append(wire,at,count); at += count+2;
        }
    } else {
        if (known && expected > wire.size()-at) return H::RESULT_DISCONNECTED;
        body = wire.substr(at,known ? expected : std::string::npos);
    }
    length = static_cast<int>(body.size());
    return H::RESULT_DONE;
}

void HTTPTransfer::GetThreadProc()
{
    int result = RESULT_CONNECT_FAIL;
    std::string body, wire;
    int length = 0;
    addrinfo hints{}, *raw = nullptr;
    hints.ai_family = AF_UNSPEC; hints.ai_socktype = SOCK_STREAM;
    if ((!mProto.empty() && mProto != "http") || mPort < 1 || mPort > 65535) result = RESULT_INVALID_ADDR;
    else if (getaddrinfo(mHost.c_str(), std::to_string(mPort).c_str(), &hints, &raw) != 0) result = RESULT_INVALID_ADDR;
    else {
        std::unique_ptr<addrinfo, decltype(&freeaddrinfo)> addresses(raw,freeaddrinfo);
        for (auto* a = raw; a && !mExiting; a = a->ai_next) {
            mSocket = socket(a->ai_family,a->ai_socktype | SOCK_CLOEXEC,a->ai_protocol);
            if (mSocket < 0) continue;
            if (fcntl(mSocket,F_SETFL,O_NONBLOCK) == 0) {
                int rc = connect(mSocket,a->ai_addr,a->ai_addrlen), error = 0;
                socklen_t size = sizeof(error);
                if (rc == 0 || (errno == EINPROGRESS && SocketWait(false,true) && getsockopt(mSocket,SOL_SOCKET,SO_ERROR,&error,&size) == 0 && error == 0)) {
                    result = RESULT_DONE; break;
                }
            }
            close(mSocket); mSocket = -1;
        }
        if (result == RESULT_DONE) {
            size_t sent = 0;
            while (sent < mSendStr.size() && !mExiting) {
                if (!SocketWait(false,true)) { result = RESULT_DISCONNECTED; break; }
                auto n = send(mSocket,mSendStr.data()+sent,mSendStr.size()-sent,MSG_NOSIGNAL);
                if (n > 0) sent += n;
                else if (n == 0 || (errno != EINTR && errno != EAGAIN && errno != EWOULDBLOCK)) { result = RESULT_DISCONNECTED; break; }
            }
            while (result == RESULT_DONE && !mExiting) {
                if (!SocketWait(true,false)) { result = RESULT_DISCONNECTED; break; }
                char buf[8192]; auto n = recv(mSocket,buf,sizeof(buf),0);
                if (!n) { result = LinuxDecodeHttp(wire,body,length); break; }
                if (n < 0) { if (errno == EINTR || errno == EAGAIN || errno == EWOULDBLOCK) continue; result = RESULT_DISCONNECTED; break; }
                if (wire.size()+static_cast<size_t>(n) > 64*1024*1024) { result = RESULT_HTTP_ERROR; break; }
                wire.append(buf,n);
            }
        }
    }
    if (mSocket >= 0) { close(mSocket); mSocket = -1; }
    if (mAborted) result = RESULT_ABORTED;
    if (result == RESULT_DONE) { mContent = std::move(body); mContentLength = length; }
    mResult = result;
    mThreadRunning = false;
    mTransferPending = false;
}
#endif

void HTTPTransfer::GetThreadProcStub(void *theArg)
{
	((HTTPTransfer*) theArg)->GetThreadProc();
}

void HTTPTransfer::PrepareTransfer(const std::string& theURL)
{
	Reset();	
	
	mTransferId = gCurTransferId++;
	mURL = theURL;
	mProto.clear();	
	mExiting = false;
	mAborted = false;
	mResult = RESULT_NOT_COMPLETED;
	mContent.erase();
	mContentLength = 0;

	mPort = 80;
		
	int aSSPos = mURL.find("//");
	int aPos = 0;
	
	if (aSSPos != -1)
		aPos = aSSPos + 2;

	if (aSSPos != -1)
		mProto = mURL.substr(0, aSSPos-1);

	int aSlashPos = mURL.find("/", aPos);
	if (aSlashPos != -1)
	{
		mHost = mURL.substr(aPos, aSlashPos-aPos);
		mPath = mURL.substr(aSlashPos);
	}
	else
	{
		mHost = mURL.substr(aPos);
		mPath = "/";
	}

	int aSemiPos = (int) mHost.find(':');
	if (aSemiPos != -1)
	{
		mPort = atoi(mHost.substr(aSemiPos + 1).c_str());
		mHost = mHost.substr(0, aSemiPos);
	}	
}

void HTTPTransfer::StartTransfer()
{	
	mTransferPending = true;

	                                                             
	if ((gSexierAppBase != NULL) && (gSexierAppBase->mPlayingDemoBuffer))
		return;

	mThreadRunning = true;
	#ifdef _WIN32
	_beginthread(GetThreadProcStub, 0, this);
#else
	try { mWorker = std::thread(&HTTPTransfer::GetThreadProc, this); }
	catch (...) { mResult = RESULT_SOCKET_ERROR; mThreadRunning = false; mTransferPending = false; }
#endif
}

void HTTPTransfer::GetHelper(const std::string& theURL)
{
	PrepareTransfer(theURL);

	mSendStr = 
		"GET " + mPath + " HTTP/1.0\r\n" 
		"User-Agent: Mozilla/4.0 (compatible; popcap)\r\n"
		"Host: " + mHost + "\r\n"
		"Connection: close\r\n" +
		"\r\n";

	StartTransfer();
}

void HTTPTransfer::PostHelper(const std::string& theURL, const std::string& theParams)
{
	PrepareTransfer(theURL);

	mSendStr = 
		"POST " + mPath + " HTTP/1.0\r\n" 
		"Content-Type: application/x-www-form-urlencoded\r\n" + 
		"User-Agent: Mozilla/4.0 (compatible; popcap)\r\n"
		"Host: " + mHost + "\r\n"
		"Content-Length: " + std::to_string(theParams.length()) + "\r\n" +
		"Connection: close\r\n" +
		"\r\n" + theParams;

	StartTransfer();
}

void HTTPTransfer::Get(const std::string& theURL)
{
	mSpecifiedBaseURL = "";
	mSpecifiedRelURL = theURL;
	GetHelper(theURL);
}

void HTTPTransfer::Post(const std::string& theURL, const std::string& theParams)
{
	mSpecifiedBaseURL = "";
	mSpecifiedRelURL = theURL;
	PostHelper(theURL, theParams);
}

void HTTPTransfer::Get(const std::string& theBaseURL, const std::string& theRelURL)
{
	mSpecifiedBaseURL = theBaseURL;
	mSpecifiedRelURL = theRelURL;
	
	GetHelper(GetAbsURL(theBaseURL, theRelURL));
}

void HTTPTransfer::Post(const std::string& theBaseURL, const std::string& theRelURL, const std::string& theParams)
{
	mSpecifiedBaseURL = theBaseURL;
	mSpecifiedRelURL = theRelURL;
	
	PostHelper(GetAbsURL(theBaseURL, theRelURL), theParams);
}

void HTTPTransfer::SendRequestString(const std::string& theHost, const std::string& theSendString)
{
	mSpecifiedBaseURL.erase();
	mSpecifiedRelURL.erase();
	PrepareTransfer(theHost);
	mSendStr = theSendString;
	StartTransfer();
}

void HTTPTransfer::Abort()
{	
	mAborted = true;
	mExiting = true;	
}

void HTTPTransfer::Reset()
{	
	#ifdef _WIN32
	if (mThreadRunning)
	{
		Abort();
		WaitFor();
	}
#else
	if (mWorker.joinable()) { if (mThreadRunning) Abort(); mWorker.join(); }
	mTransferPending = false;
#endif	

	mResult = RESULT_NOT_STARTED;
	mDemoLastKnownResult = RESULT_NOT_STARTED;
	mTransferId = gCurTransferId++;	
	mContent.erase();
	mExiting = false;
	mAborted = false;
	mURL.erase();
	mSendStr.erase();	
	mPath.erase();
}

static int aLastThreadId = 0;

void HTTPTransfer::UpdateStatus()
{	
	                                                                                      
	                         

	if (gSexierAppBase != NULL)
	{
		if (gSexierAppBase->mPlayingDemoBuffer)
		{
			                                                                              
			if (gSexierAppBase->PrepareDemoCommand(false))
			{
				if ((!gSexierAppBase->mDemoIsShortCmd) && (gSexierAppBase->mDemoCmdNum == DEMO_HTTP_RESULT))
				{
					int anOldBufferPos = gSexierAppBase->mDemoBuffer.mReadBitPos;

					                                                                        
					                                
					int aTransferId = gSexierAppBase->mDemoBuffer.ReadLong();
					
					if (aTransferId == mTransferId)
					{
						                             
						mResult = gSexierAppBase->mDemoBuffer.ReadByte();
						mContent = gSexierAppBase->mDemoBuffer.ReadString();
						mDemoLastKnownResult = mResult;
						gSexierAppBase->mDemoNeedsCommand = true;
						if (mResult != RESULT_NOT_COMPLETED) mTransferPending = false;

						       
						                                                                                                                                                           
					}
					else
					{
						                  
						gSexierAppBase->mDemoBuffer.mReadBitPos = anOldBufferPos;
					}
				}
			}
		}
		else if ((gSexierAppBase->mRecordingDemoBuffer) && (mResult != mDemoLastKnownResult))
		{
			       
			                                                                                                                                                                  

			                           
			gSexierAppBase->WriteDemoTimingBlock();
			gSexierAppBase->mDemoBuffer.WriteNumBits(0, 1);
			gSexierAppBase->mDemoBuffer.WriteNumBits(DEMO_HTTP_RESULT, 5);
			gSexierAppBase->mDemoBuffer.WriteLong(mTransferId);
			gSexierAppBase->mDemoBuffer.WriteByte(mResult);

			                                                                                  
			if (mResult == RESULT_NOT_COMPLETED)
				gSexierAppBase->mDemoBuffer.WriteString("");
			else
				gSexierAppBase->mDemoBuffer.WriteString(mContent);

			mDemoLastKnownResult = mResult;
		}
	}
}

void HTTPTransfer::WaitFor()
{
	while (mTransferPending)
	{
		UpdateStatus();
		Sleep(20);
	}
}

int HTTPTransfer::GetResultCode()
{
	UpdateStatus();
	return mResult;
}

std::string HTTPTransfer::GetContent()
{
	UpdateStatus();
	if (mResult == RESULT_NOT_COMPLETED)
		return "";
	return mContent;
}
