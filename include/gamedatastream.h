#pragma once

#include <concepts>
#include <map>

#include <QByteArray>
#include <QDataStream>
#include <QIODevice>
#include <QString>
#include <QtTypes>

class GameDataStream : public QDataStream
{
public:
	using QDataStream::operator<<;
	using QDataStream::operator>>;
	using QDataStream::readRawData;

	enum class Platform
	{
		PC32, // PC (32-bit)
		PC64, // PC (64-bit)
		PS2,  // Sony PlayStation 2 (2000)
		GC,   // Nintendo GameCube (2001)
		XBOX, // Microsoft Xbox (2001)
		X360, // Microsoft Xbox 360 (2005)
		PS3,  // Sony PlayStation 3 (2006)
		WII,  // Nintendo Wii (2006)
		PSV,  // Sony PlayStation Vita (2011)
		WIIU, // Nintendo Wii U (2012)
		PS4,  // Sony PlayStation 4 (2013)
		XB1,  // Microsoft Xbox One (2013)
		SW,   // Nintendo Switch (2017)
		PS5,  // Sony PlayStation 5 (2020)
		XBS,  // Microsoft Xbox Series (2020)
		SW2   // Nintendo Switch 2 (2025)
	};

	enum class BitWidth : quint32
	{
		x32 = 32,
		x64 = 64
	};

	enum class SeekOrigin
	{
		Begin,
		Current,
		End
	};

	// Reimplemented QDataStream constructors which take and set a platform.

	GameDataStream(Platform platform);

	GameDataStream(QIODevice* d, Platform platform);

	GameDataStream(const QByteArray& a, Platform platform);

	GameDataStream(QByteArray* a, QIODeviceBase::OpenMode flags, Platform platform);

	// The stream's currently set platform.
	Platform platform() const;

	// Set the stream's platform.
	// This updates its byte order and bit width.
	void setPlatform(Platform platform);

	// The stream's currently set bit width.
	BitWidth bitWidth() const;

	// The stream's currently set bit width in bytes.
	quint32 bitWidthInBytes() const;

	// Sets the stream's bit width.
	void setBitWidth(BitWidth bitWidth);

	// QDataStream automatically switches to its specified precision even when
	// the type in question is not that precision. Instead, read/write them as
	// integers such that operations remain consistent with the type's width.

	GameDataStream& operator>>(float& f);

	GameDataStream& operator<<(float f);

	GameDataStream& operator>>(double& f);

	GameDataStream& operator<<(double f);

	// Read/write the correct bit width for pointers.

	template <typename T>
	GameDataStream& operator>>(T*& ptr);

	GameDataStream& operator<<(const void* ptr);

	// QDataStream has:
	// QDataStream &operator>>(char *&str);
	// QDataStream &operator<<(const char *str);
	// Those actually use a length field plus data. They do not apply to C strings.
	// Replace them with operators that match the T* operators above.

	GameDataStream& operator>>(char*& ptr);

	GameDataStream& operator<<(const char* ptr);
	
	// Returns a value read from the stream.
	template <typename T>
		requires requires(GameDataStream& stream, T& value) { stream >> value; }
	T read();

	// Returns a value read from the stream without affecting the position.
	template <typename T>
		requires requires(GameDataStream& stream, T& value) { stream >> value; }
	T peek();

	// Read/write the correct bit width for size_t.

	GameDataStream& readSize(size_t& value);

	size_t readSize();

	GameDataStream& writeSize(size_t value);

	// Read data into a string until a null terminator is reached.
	GameDataStream& readString(QString& string);

	QString readString();

	// Read a specified number of bytes into a string.
	GameDataStream& readString(QString& string, quint32 length);

	QString readString(quint32 length);

	// Write a string.
	// Optionally limited to a maximum length and/or null terminated.
	// Returns the number of bytes written excluding the optional null terminator.
	qint64 writeString(const QString& string, bool nullTerminated = false, qint64 length = -1);

	// Read a C string from a given location into a given QString.
	GameDataStream& readCString(char*& ptr, QString& string, bool readPtr = true, bool acceptNullptr = false);

	// Read a C string from a given location.
	// Returns a new string with the data read.
	QString readCString(char*& ptr, bool readPtr = true, bool acceptNullptr = false);

	// Writes the pointer, seeks there, writes the string, and seeks back.
	qint64 writeCString(const char* ptr, const QString& string, bool writePtr = true, bool acceptNullptr = false);

	// Read a specified number of bytes from this stream.
	// The data is written to a specified offset in another stream.
	// By default, that offset is the current offset of this stream.
	// This is most useful for storing unknown data and padding to prevent data loss.
	qint64 readRawData(GameDataStream& stream, quint32 length, qint64 position = -1);

	// The following act as shortcuts to frequently-used functions so that
	// device() doesn't need to be written each time.

	bool open(QIODeviceBase::OpenMode mode);

	void close();

	qint64 pos() const;

	bool seek(qint64 pos);
	
	qint64 size() const;

	// Seek to an address stored as a pointer.
	bool seek(const void* ptr);

	// Seek to an offset relative to an origin point.
	bool seek(qint64 offset, SeekOrigin origin);

	// Align the cursor to the next position on the specified alignment.
	// Alignment must be a power of two >= 1, e.g., 8, 16, 32, etc.
	bool align(qint64 alignment);

	bool alignToBitWidth();

	// Returns the supplied integer aligned to the specified alignment.
	template <typename Tv, typename Ta>
		requires std::integral<Tv> && std::integral<Ta>
	static Tv aligned(Tv value, Ta alignment);

	template <typename T>
		requires std::integral<T>
	static T alignedToBitWidth(T value);

	// Returns a pointer adjusted by a base offset.

	template <typename T>
	static T* addBasePtr(const T* ptr, const void* base);

	template <typename T>
	static T* subtractBasePtr(const T* ptr, const void* base);

	template <typename Tp, typename Tb>
		requires std::integral<Tb>
	static Tp* addBaseOffset(const Tp* ptr, Tb base);

	template <typename Tp, typename Tb>
		requires std::integral<Tb>
	static Tp* subtractBaseOffset(const Tp* ptr, Tb base);

private:
	struct PlatformInfo
	{
		ByteOrder byteOrder;
		BitWidth bitWidth;
	};

	const std::map<Platform, PlatformInfo> platformInfo =
	{
		{ Platform::PC32, { .byteOrder = ByteOrder::LittleEndian, .bitWidth = BitWidth::x32 } },
		{ Platform::PC64, { .byteOrder = ByteOrder::LittleEndian, .bitWidth = BitWidth::x64 } },
		{ Platform::PS2,  { .byteOrder = ByteOrder::LittleEndian, .bitWidth = BitWidth::x32 } },
		{ Platform::GC,   { .byteOrder = ByteOrder::BigEndian,    .bitWidth = BitWidth::x32 } },
		{ Platform::XBOX, { .byteOrder = ByteOrder::LittleEndian, .bitWidth = BitWidth::x32 } },
		{ Platform::X360, { .byteOrder = ByteOrder::BigEndian,    .bitWidth = BitWidth::x32 } },
		{ Platform::PS3,  { .byteOrder = ByteOrder::BigEndian,    .bitWidth = BitWidth::x32 } },
		{ Platform::WII,  { .byteOrder = ByteOrder::BigEndian,    .bitWidth = BitWidth::x32 } },
		{ Platform::PSV,  { .byteOrder = ByteOrder::LittleEndian, .bitWidth = BitWidth::x32 } },
		{ Platform::WIIU, { .byteOrder = ByteOrder::BigEndian,    .bitWidth = BitWidth::x32 } },
		{ Platform::PS4,  { .byteOrder = ByteOrder::LittleEndian, .bitWidth = BitWidth::x64 } },
		{ Platform::XB1,  { .byteOrder = ByteOrder::LittleEndian, .bitWidth = BitWidth::x64 } },
		{ Platform::SW,   { .byteOrder = ByteOrder::LittleEndian, .bitWidth = BitWidth::x64 } },
		{ Platform::PS5,  { .byteOrder = ByteOrder::LittleEndian, .bitWidth = BitWidth::x64 } },
		{ Platform::XBS,  { .byteOrder = ByteOrder::LittleEndian, .bitWidth = BitWidth::x64 } },
		{ Platform::SW2,  { .byteOrder = ByteOrder::LittleEndian, .bitWidth = BitWidth::x64 } }
	};

	Platform mPlatform;
	BitWidth mBitWidth;

	// Checks that a pointer is not nullptr and is not at or beyond the EOF.
	bool isPastEof(const void* ptr) const;

	// Read the correct bit width for the pointer.
	template<typename T>
	void readPtr(T*& ptr);

	// Write the correct bit width for the pointer.
	void writePtr(const void* ptr);
};

template <typename T>
GameDataStream& GameDataStream::operator>>(T*& ptr)
{
	readPtr(ptr);
	return *this;
}

template <typename T>
	requires requires(GameDataStream& stream, T& value) { stream >> value; }
T GameDataStream::read()
{
	T value{};
	*this >> value;
	return value;
}

template <typename T>
	requires requires(GameDataStream& stream, T& value) { stream >> value; }
T GameDataStream::peek()
{
	auto pos = device()->pos();
	T value = read<T>();
	device()->seek(pos);
	return value;
}

template <typename Tv, typename Ta>
	requires std::integral<Tv>&& std::integral<Ta>
Tv GameDataStream::aligned(Tv value, Ta alignment)
{
	if (alignment <= 0 || (alignment & (alignment - 1)) != 0)
		return value;
	return (value + alignment - 1) & ~(alignment - 1);
}

template <typename T>
	requires std::integral<T>
T GameDataStream::alignedToBitWidth(T value)
{
	return aligned(value, bitWidthInBytes());
}

template <typename T>
T* GameDataStream::addBasePtr(const T* ptr, const void* base)
{
	quintptr ptrTmp = reinterpret_cast<quintptr>(ptr);
	quintptr baseTmp = reinterpret_cast<quintptr>(base);
	return reinterpret_cast<T*>(ptrTmp + baseTmp);
}

template <typename T>
T* GameDataStream::subtractBasePtr(const T* ptr, const void* base)
{
	quintptr ptrTmp = reinterpret_cast<quintptr>(ptr);
	quintptr baseTmp = reinterpret_cast<quintptr>(base);
	return reinterpret_cast<T*>(ptrTmp - baseTmp);
}

template <typename Tp, typename Tb>
	requires std::integral<Tb>
Tp* GameDataStream::addBaseOffset(const Tp* ptr, Tb base)
{
	quintptr ptrTmp = reinterpret_cast<quintptr>(ptr);
	quintptr baseTmp = static_cast<quintptr>(base);
	return reinterpret_cast<Tp*>(ptrTmp + baseTmp);
}

template <typename Tp, typename Tb>
	requires std::integral<Tb>
Tp* GameDataStream::subtractBaseOffset(const Tp* ptr, Tb base)
{
	quintptr ptrTmp = reinterpret_cast<quintptr>(ptr);
	quintptr baseTmp = static_cast<quintptr>(base);
	return reinterpret_cast<Tp*>(ptrTmp - baseTmp);
}

template<typename T>
void GameDataStream::readPtr(T*& ptr)
{
	if (mBitWidth == BitWidth::x32)
	{
		quint32 tmp = 0;
		*this >> tmp;
		ptr = reinterpret_cast<T*>(static_cast<quintptr>(tmp));
	}
	else
	{
		quint64 tmp = 0;
		*this >> tmp;
		ptr = reinterpret_cast<T*>(static_cast<quintptr>(tmp));
	}
}
