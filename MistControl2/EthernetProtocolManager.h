#pragma once
#include <vector>
#include <string>
#include "Common.h"
#include "MistControlInfo.h"

/*
	<송신>
	--컨트롤 모드, 램프상태 수정--
	[CM0] : 수동, 램프밝기 0
	[CM5] : 수동, 램프밝기 5
	[CA0] : 자동, 램프밝기 0
	[CA5] : 자동, 램프밝기 5

	--임계거리 수정-- 
	[CRXXXXX] : XXXXX로 임계거리 수정

	--현재 상태정보 요청--
	[CQ] : 현재 상태정보 요청

<수신>
	--컨트롤러 메시지--
	[R00500,S:04000,CA1,DX0] :
	- 패킷 길이 : 24
	- R00500 = 임계거리 500m. 인덱스 : 2~6
	- S:04000 = 가시거리1 4000m 인덱스 : 10~14
	- A(M) = 제어모드. A:자동, M:수동. 인덱스 : 17
	- 0~9 = 램프 밝기. 인덱스:18
	- DX0 = 점멸 방법. 1:점등식, 2:전체점멸식, 3:순차점멸식. 인덱스 : 22
*/

class CProtocolException : public CException
{

};

class Packet
{
public:
	enum {
		PACKET_LENGTH=24,
		MAX_BUFFER_LENGTH=1024,
		START_BYTE=0x20,
		END_BYTE=0x30,
	};
private:
	int m_nCurPos;
	BYTE m_packet[MAX_BUFFER_LENGTH];
public:
	Packet();
	void AddByte(BYTE aByte);
	void Clear();
	int GetSize() const;
	const char* GetBuffer() const;
	std::string GetString() const;
};

class CEthernetProtocolManager
{
public:
	static MistControlInfo Parse(const Packet& packet);
};