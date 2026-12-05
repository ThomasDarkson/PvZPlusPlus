#include "DataSync.h"
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <limits>
#include <stdexcept>

DataReader::DataReader()
{
	mFile = nullptr;
	mData = nullptr;
	mDataLen = 0;
	mDataPos = 0;
	mOwnData = false;
}

                     
DataReader::~DataReader()
{
	if (mFile)
	{
		fclose(mFile);
		mFile = nullptr;
	}

	if (mOwnData)
	{
		delete[] mData;
	}

	mData = nullptr;
	mDataLen = 0;
	mDataPos = 0;
	mOwnData = false;
}

bool DataReader::OpenFile(const std::string& theFileName)
{
	mFile = fopen(theFileName.c_str(), "rb");
	return mFile;
}

void DataReader::OpenMemory(const void* theData, unsigned long theDataLen, bool takeOwnership)
{
	if (mFile)
	{
		fclose(mFile);
		mFile = nullptr;
	}
	if (mOwnData)
	{
		delete[] mData;
	}

	mData = (char*)theData;
	mDataLen = theDataLen;
	mDataPos = 0;
	mOwnData = takeOwnership;
}

void DataReader::Close()
{
	if (mFile)
	{
		fclose(mFile);
		mFile = nullptr;
	}
}

          
void DataReader::ReadBytes(void* theMem, unsigned long theNumBytes)
{
	if (mData)
	{
		if (theNumBytes > mDataLen - mDataPos)
		{
			throw DataReaderException();
		}

		memcpy(theMem, mData + mDataPos, theNumBytes);
		mDataPos += theNumBytes;
	}
	else if (!mFile || fread(theMem, sizeof(char), theNumBytes, mFile) != theNumBytes)
	{
		throw DataReaderException();
	}
}

void DataReader::Rewind(unsigned long theNumBytes)
{
	theNumBytes = (std::min)(theNumBytes, mDataPos);
	mDataPos -= theNumBytes;
}

unsigned short DataReader::ReadShort()
{
	unsigned short aShort;
	ReadBytes(&aShort, sizeof(aShort));
	return aShort;
}

unsigned long DataReader::ReadLong()
{
	std::uint32_t aLong;
	ReadBytes(&aLong, sizeof(aLong));
	return aLong;
}

unsigned char DataReader::ReadByte()
{
	unsigned char aChar;
	ReadBytes(&aChar, sizeof(aChar));
	return aChar;
}

bool DataReader::ReadBool()
{
	bool aBool;
	ReadBytes(&aBool, sizeof(aBool));
	return aBool;
}

float DataReader::ReadFloat()
{
	float aFloat;
	ReadBytes(&aFloat, sizeof(aFloat));
	return aFloat;
}

double DataReader::ReadDouble()
{
	double aDouble;
	ReadBytes(&aDouble, sizeof(aDouble));
	return aDouble;
}

void DataReader::ReadString(SexierString& theStr)
{
	unsigned int aStrLen = ReadShort();
	theStr.resize(aStrLen);
	ReadBytes(theStr.data(), aStrLen);
}

                                                                                                    

          
DataSync::DataSync(DataReader& theReader)
{
	Reset();
	mReader = &theReader;
}

          
DataSync::DataSync(DataWriter& theWriter)
{
	Reset();
	mWriter = &theWriter;
}

          
DataSync::~DataSync()
{
}

          
void DataSync::ResetPointerTable()
{
	mIntToPointerMap.clear();
	mPointerToIntMap.clear();
	mPointerSyncList.clear();
	mCurPointerIndex = 1;
	mPointerToIntMap[nullptr] = 0;
	mIntToPointerMap[0] = nullptr;
}

void DataSync::Reset()
{
	mReader = nullptr;
	mWriter = nullptr;
	ResetPointerTable();
}

void DataSync::SyncBytes(void* theData, unsigned long theDataLen)
{
	if (mReader)
	{
		mReader->ReadBytes(theData, theDataLen);
	}
	else
	{
		mWriter->WriteBytes(theData, theDataLen);
	}
}

void DataSync::SyncLong(unsigned long& theNum)
{
	if (mReader)
		theNum = static_cast<unsigned long>(static_cast<std::uint32_t>(mReader->ReadLong()));
	else
		mWriter->WriteLong(static_cast<std::uint32_t>(theNum));
}

void DataSync::SyncLong(char& theNum)
{
	if (mReader)
		theNum = static_cast<char>(static_cast<std::uint32_t>(mReader->ReadLong()));
	else
		mWriter->WriteLong(static_cast<std::uint32_t>(theNum));
}

void DataSync::SyncLong(short& theNum)
{
	if (mReader)
		theNum = static_cast<short>(static_cast<std::uint32_t>(mReader->ReadLong()));
	else
		mWriter->WriteLong(static_cast<std::uint32_t>(theNum));
}

void DataSync::SyncLong(long& theNum)
{
	if (mReader)
		theNum = static_cast<long>(static_cast<std::uint32_t>(mReader->ReadLong()));
	else
		mWriter->WriteLong(static_cast<std::uint32_t>(theNum));
}

void DataSync::SyncLong(unsigned char& theNum)
{
	if (mReader)
		theNum = static_cast<unsigned char>(static_cast<std::uint32_t>(mReader->ReadLong()));
	else
		mWriter->WriteLong(static_cast<std::uint32_t>(theNum));
}

void DataSync::SyncLong(unsigned short& theNum)
{
	if (mReader)
		theNum = static_cast<unsigned short>(static_cast<std::uint32_t>(mReader->ReadLong()));
	else
		mWriter->WriteLong(static_cast<std::uint32_t>(theNum));
}

void DataSync::SyncLong(int& theNum)
{
	if (mReader)
		theNum = static_cast<int>(static_cast<std::uint32_t>(mReader->ReadLong()));
	else
		mWriter->WriteLong(static_cast<std::uint32_t>(theNum));
}

void DataSync::SyncSLong(long& theNum)
{
	if (mReader)
		theNum = static_cast<long>(static_cast<std::int32_t>(mReader->ReadLong()));
	else
		mWriter->WriteLong(static_cast<std::int32_t>(theNum));
}

void DataSync::SyncSLong(char& theNum)
{
	if (mReader)
		theNum = static_cast<char>(static_cast<std::int32_t>(mReader->ReadLong()));
	else
		mWriter->WriteLong(static_cast<std::int32_t>(theNum));
}

void DataSync::SyncSLong(short& theNum)
{
	if (mReader)
		theNum = static_cast<short>(static_cast<std::int32_t>(mReader->ReadLong()));
	else
		mWriter->WriteLong(static_cast<std::int32_t>(theNum));
}

void DataSync::SyncSLong(int& theNum)
{
	if (mReader)
		theNum = static_cast<int>(static_cast<std::int32_t>(mReader->ReadLong()));
	else
		mWriter->WriteLong(static_cast<std::int32_t>(theNum));
}

void DataSync::SyncSLong(unsigned char& theNum)
{
	if (mReader)
		theNum = static_cast<unsigned char>(static_cast<std::int32_t>(mReader->ReadLong()));
	else
		mWriter->WriteLong(static_cast<std::int32_t>(theNum));
}

void DataSync::SyncSLong(unsigned short& theNum)
{
	if (mReader)
		theNum = static_cast<unsigned short>(static_cast<std::int32_t>(mReader->ReadLong()));
	else
		mWriter->WriteLong(static_cast<std::int32_t>(theNum));
}

void DataSync::SyncSLong(unsigned long& theNum)
{
	if (mReader)
		theNum = static_cast<unsigned long>(static_cast<std::int32_t>(mReader->ReadLong()));
	else
		mWriter->WriteLong(static_cast<std::int32_t>(theNum));
}

void DataSync::SyncShort(unsigned short& theNum)
{
	if (mReader)
		theNum = static_cast<unsigned short>(static_cast<std::uint16_t>(mReader->ReadShort()));
	else
		mWriter->WriteShort(static_cast<std::uint16_t>(theNum));
}

void DataSync::SyncShort(char& theNum)
{
	if (mReader)
		theNum = static_cast<char>(static_cast<std::uint16_t>(mReader->ReadShort()));
	else
		mWriter->WriteShort(static_cast<std::uint16_t>(theNum));
}

void DataSync::SyncShort(short& theNum)
{
	if (mReader)
		theNum = static_cast<short>(static_cast<std::uint16_t>(mReader->ReadShort()));
	else
		mWriter->WriteShort(static_cast<std::uint16_t>(theNum));
}

void DataSync::SyncShort(long& theNum)
{
	if (mReader)
		theNum = static_cast<long>(static_cast<std::uint16_t>(mReader->ReadShort()));
	else
		mWriter->WriteShort(static_cast<std::uint16_t>(theNum));
}

void DataSync::SyncShort(unsigned char& theNum)
{
	if (mReader)
		theNum = static_cast<unsigned char>(static_cast<std::uint16_t>(mReader->ReadShort()));
	else
		mWriter->WriteShort(static_cast<std::uint16_t>(theNum));
}

void DataSync::SyncShort(unsigned long& theNum)
{
	if (mReader)
		theNum = static_cast<unsigned long>(static_cast<std::uint16_t>(mReader->ReadShort()));
	else
		mWriter->WriteShort(static_cast<std::uint16_t>(theNum));
}

void DataSync::SyncShort(int& theNum)
{
	if (mReader)
		theNum = static_cast<int>(static_cast<std::uint16_t>(mReader->ReadShort()));
	else
		mWriter->WriteShort(static_cast<std::uint16_t>(theNum));
}

void DataSync::SyncSShort(short& theNum)
{
	if (mReader)
		theNum = static_cast<short>(static_cast<std::int16_t>(mReader->ReadShort()));
	else
		mWriter->WriteShort(static_cast<std::int16_t>(theNum));
}

void DataSync::SyncSShort(char& theNum)
{
	if (mReader)
		theNum = static_cast<char>(static_cast<std::int16_t>(mReader->ReadShort()));
	else
		mWriter->WriteShort(static_cast<std::int16_t>(theNum));
}

void DataSync::SyncSShort(long& theNum)
{
	if (mReader)
		theNum = static_cast<long>(static_cast<std::int16_t>(mReader->ReadShort()));
	else
		mWriter->WriteShort(static_cast<std::int16_t>(theNum));
}

void DataSync::SyncSShort(unsigned char& theNum)
{
	if (mReader)
		theNum = static_cast<unsigned char>(static_cast<std::int16_t>(mReader->ReadShort()));
	else
		mWriter->WriteShort(static_cast<std::int16_t>(theNum));
}

void DataSync::SyncSShort(unsigned short& theNum)
{
	if (mReader)
		theNum = static_cast<unsigned short>(static_cast<std::int16_t>(mReader->ReadShort()));
	else
		mWriter->WriteShort(static_cast<std::int16_t>(theNum));
}

void DataSync::SyncSShort(unsigned long& theNum)
{
	if (mReader)
		theNum = static_cast<unsigned long>(static_cast<std::int16_t>(mReader->ReadShort()));
	else
		mWriter->WriteShort(static_cast<std::int16_t>(theNum));
}

void DataSync::SyncSShort(int& theNum)
{
	if (mReader)
		theNum = static_cast<int>(static_cast<std::int16_t>(mReader->ReadShort()));
	else
		mWriter->WriteShort(static_cast<std::int16_t>(theNum));
}

void DataSync::SyncByte(unsigned char& theChar)
{
	if (mReader)
		theChar = static_cast<unsigned char>(static_cast<std::uint8_t>(mReader->ReadByte()));
	else
		mWriter->WriteByte(static_cast<std::uint8_t>(theChar));
}

void DataSync::SyncByte(char& theChar)
{
	if (mReader)
		theChar = static_cast<char>(static_cast<std::uint8_t>(mReader->ReadByte()));
	else
		mWriter->WriteByte(static_cast<std::uint8_t>(theChar));
}

void DataSync::SyncByte(short& theChar)
{
	if (mReader)
		theChar = static_cast<short>(static_cast<std::uint8_t>(mReader->ReadByte()));
	else
		mWriter->WriteByte(static_cast<std::uint8_t>(theChar));
}

void DataSync::SyncByte(long& theChar)
{
	if (mReader)
		theChar = static_cast<long>(static_cast<std::uint8_t>(mReader->ReadByte()));
	else
		mWriter->WriteByte(static_cast<std::uint8_t>(theChar));
}

void DataSync::SyncByte(unsigned short& theChar)
{
	if (mReader)
		theChar = static_cast<unsigned short>(static_cast<std::uint8_t>(mReader->ReadByte()));
	else
		mWriter->WriteByte(static_cast<std::uint8_t>(theChar));
}

void DataSync::SyncByte(unsigned long& theChar)
{
	if (mReader)
		theChar = static_cast<unsigned long>(static_cast<std::uint8_t>(mReader->ReadByte()));
	else
		mWriter->WriteByte(static_cast<std::uint8_t>(theChar));
}

void DataSync::SyncByte(int& theChar)
{
	if (mReader)
		theChar = static_cast<int>(static_cast<std::uint8_t>(mReader->ReadByte()));
	else
		mWriter->WriteByte(static_cast<std::uint8_t>(theChar));
}

void DataSync::SyncSByte(char& theChar)
{
	if (mReader)
		theChar = static_cast<char>(static_cast<std::int8_t>(mReader->ReadByte()));
	else
		mWriter->WriteByte(static_cast<std::int8_t>(theChar));
}

void DataSync::SyncSByte(short& theChar)
{
	if (mReader)
		theChar = static_cast<short>(static_cast<std::int8_t>(mReader->ReadByte()));
	else
		mWriter->WriteByte(static_cast<std::int8_t>(theChar));
}

void DataSync::SyncSByte(long& theChar)
{
	if (mReader)
		theChar = static_cast<long>(static_cast<std::int8_t>(mReader->ReadByte()));
	else
		mWriter->WriteByte(static_cast<std::int8_t>(theChar));
}

void DataSync::SyncSByte(unsigned char& theChar)
{
	if (mReader)
		theChar = static_cast<unsigned char>(static_cast<std::int8_t>(mReader->ReadByte()));
	else
		mWriter->WriteByte(static_cast<std::int8_t>(theChar));
}

void DataSync::SyncSByte(unsigned short& theChar)
{
	if (mReader)
		theChar = static_cast<unsigned short>(static_cast<std::int8_t>(mReader->ReadByte()));
	else
		mWriter->WriteByte(static_cast<std::int8_t>(theChar));
}

void DataSync::SyncSByte(unsigned long& theChar)
{
	if (mReader)
		theChar = static_cast<unsigned long>(static_cast<std::int8_t>(mReader->ReadByte()));
	else
		mWriter->WriteByte(static_cast<std::int8_t>(theChar));
}

void DataSync::SyncSByte(int& theChar)
{
	if (mReader)
		theChar = static_cast<int>(static_cast<std::int8_t>(mReader->ReadByte()));
	else
		mWriter->WriteByte(static_cast<std::int8_t>(theChar));
}

void DataSync::SyncBool(bool& theBool)
{
	if (mReader)
	{
		theBool = mReader->ReadBool();
	}
	else
	{
		mWriter->WriteBool(theBool);
	}
}

void DataSync::SyncFloat(float& theFloat)
{
	if (mReader)
	{
		theFloat = mReader->ReadFloat();
	}
	else
	{
		mWriter->WriteFloat(theFloat);
	}
}

void DataSync::SyncDouble(double& theDouble)
{
	if (mReader)
	{
		theDouble = mReader->ReadDouble();
	}
	else
	{
		mWriter->WriteDouble(theDouble);
	}
}

void DataSync::SyncString(SexierString& theStr)
{
	if (mReader)
	{
		mReader->ReadString(theStr);
	}
	else
	{
		mWriter->WriteString(theStr);
	}
}

                                                                                                    

DataWriter::DataWriter()
{
	mFile = nullptr;
	mData = nullptr;
	mDataLen = 0;
	mCapacity = 0;
}

                     
DataWriter::~DataWriter()
{
	if (mFile)
	{
		fclose(mFile);
		mFile = nullptr;
	}

	delete[] mData;
	mData = nullptr;
	mDataLen = 0;
	mCapacity = 0;
}

bool DataWriter::OpenFile(const std::string& theFileName)
{
	mFile = fopen(theFileName.c_str(), "wb");
	return mFile;
}

void DataWriter::Close()
{
	if (mFile)
	{
		fclose(mFile);
		mFile = nullptr;
	}
}

          
void DataWriter::EnsureCapacity(unsigned long theNumBytes)
{
	if (mCapacity < theNumBytes)
	{
		                                                                
		do { mCapacity <<= 1; } while (mCapacity < theNumBytes);

		                  
		char* aData = new char[mCapacity];
		                                          
		memcpy(aData, mData, mDataLen);
		                           
		delete[] mData;
		mData = aData;
	}
}

void DataWriter::OpenMemory(unsigned long theReserveAmount)
{
	if (mFile)
	{
		fclose(mFile);
		mFile = nullptr;
	}
	delete[] mData;
	mData = 0;
	mDataLen = 0;
	mCapacity = 0;

	if (theReserveAmount < 32)
		theReserveAmount = 32;
	mData = new char[theReserveAmount];
	mCapacity = theReserveAmount;
}

void DataWriter::WriteBytes(const void* theData, unsigned long theDataLen)
{
	if (mData)
	{
		EnsureCapacity(mDataLen + theDataLen);
		memcpy(mData + mDataLen, theData, theDataLen);
		mDataLen += theDataLen;
	}
	else if (mFile)
	{
		fwrite(theData, sizeof(unsigned char), theDataLen, mFile);
	}
}

          
void DataWriter::WriteLong(unsigned long theLong)
{
	            
	   
	                                                    
	                                                 
	                                     
	   
	                 
	   
	                                                                               
	   
	const std::uint32_t wire = static_cast<std::uint32_t>(theLong);
	WriteBytes(&wire, sizeof(wire));
}

          
void DataWriter::WriteShort(unsigned short theShort)
{
	            
	   
	                                            
	                                          
	                             
	   
	                 
	   
	                                                                        
	   
	WriteBytes(&theShort, sizeof(unsigned short));
}

void DataWriter::WriteByte(unsigned char theChar)
{
	WriteBytes(&theChar, sizeof(unsigned char));
}

void DataWriter::WriteBool(bool theBool)
{
	WriteBytes(&theBool, sizeof(bool));
}

void DataWriter::WriteFloat(float theFloat)
{
	WriteBytes(&theFloat, sizeof(float));
}

void DataWriter::WriteDouble(double theDouble)
{
	WriteBytes(&theDouble, sizeof(double));
}

          
void DataWriter::WriteString(const SexierString& theStr)
{
	unsigned short aStrLen = (unsigned short)theStr.length();
	WriteShort(aStrLen);
	WriteBytes(theStr.c_str(), (unsigned long)aStrLen);
}

namespace {
void PatchData(char* data, unsigned long length, unsigned long pos, std::uint32_t value, unsigned width)
{
    if (!data || pos > length || width > length - pos) throw std::out_of_range("DataWriter patch");
    for (unsigned i = 0; i < width; ++i) data[pos+i] = static_cast<char>(value >> (8*i));
}
}
void DataWriter::SetLong(unsigned long pos, unsigned long value) { PatchData(mData, mDataLen, pos, value, 4); }
void DataWriter::SetShort(unsigned int pos, unsigned long value) { PatchData(mData, mDataLen, pos, value, 2); }
void DataWriter::SetByte(unsigned int pos, unsigned long value) { PatchData(mData, mDataLen, pos, value, 1); }
bool DataWriter::WriteToFile(const std::string& name)
{
    if (!mData) return false;
    FILE* out = fopen(name.c_str(), "wb");
    if (!out) return false;
    const bool written = fwrite(mData, 1, mDataLen, out) == mDataLen;
    return fclose(out) == 0 && written;
}
