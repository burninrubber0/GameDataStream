#include <gamedatastream.h>

#include <bit>
#include <map>

#include <QByteArray>
#include <QDataStream>
#include <QIODevice>
#include <QString>
#include <QtTypes>

GameDataStream::GameDataStream(Platform platform)
	: QDataStream()
{
	setPlatform(platform);
}

GameDataStream::GameDataStream(QIODevice* device, Platform platform)
	: QDataStream(device)
{
	setPlatform(platform);
}

GameDataStream::GameDataStream(const QByteArray& a, Platform platform)
	: QDataStream(a)
{
	setPlatform(platform);
}

GameDataStream::GameDataStream(QByteArray* a, QIODeviceBase::OpenMode mode, Platform platform)
	: QDataStream(a, mode)
{
	setPlatform(platform);
}

GameDataStream::Platform GameDataStream::platform() const
{
	return mPlatform;
}

void GameDataStream::setPlatform(Platform platform)
{
	mPlatform = platform;
	setByteOrder(platformInfo.at(mPlatform).byteOrder);
	setBitWidth(platformInfo.at(mPlatform).bitWidth);
}

GameDataStream::BitWidth GameDataStream::bitWidth() const
{
	return mBitWidth;
}

quint32 GameDataStream::bitWidthInBytes() const
{
	return static_cast<quint32>(mBitWidth) / 8;
}

void GameDataStream::setBitWidth(BitWidth bitWidth)
{
	mBitWidth = bitWidth;
}

GameDataStream& GameDataStream::operator>>(float& f)
{
	quint32 tmp = 0;
	*this >> tmp;
	f = std::bit_cast<float>(tmp);
	return *this;
}

GameDataStream& GameDataStream::operator<<(float f)
{
	*this << std::bit_cast<quint32>(f);
	return *this;
}

GameDataStream& GameDataStream::operator>>(double& f)
{
	quint64 tmp = 0;
	*this >> tmp;
	f = std::bit_cast<double>(tmp);
	return *this;
}

GameDataStream& GameDataStream::operator<<(double f)
{
	*this << std::bit_cast<quint64>(f);
	return *this;
}

GameDataStream& GameDataStream::operator<<(const void* ptr)
{
	writePtr(ptr);
	return *this;
}

GameDataStream& GameDataStream::operator>>(char*& ptr)
{
	readPtr(ptr);
	return *this;
}

GameDataStream& GameDataStream::operator<<(const char* ptr)
{
	writePtr(ptr);
	return *this;
}

GameDataStream& GameDataStream::readSize(size_t& value)
{
	if (mBitWidth == BitWidth::x32)
	{
		quint32 tmp = 0;
		*this >> tmp;
		value = static_cast<size_t>(tmp);
	}
	else
	{
		quint64 tmp = 0;
		*this >> tmp;
		value = static_cast<size_t>(tmp);
	}
	return *this;
}

size_t GameDataStream::readSize()
{
	size_t size;
	readSize(size);
	return size;
}

GameDataStream& GameDataStream::writeSize(size_t value)
{
	if (mBitWidth == BitWidth::x32)
		*this << static_cast<quint32>(value);
	else
		*this << static_cast<quint64>(value);
	return *this;
}

GameDataStream& GameDataStream::readString(QString& string)
{
	string.clear();
	QByteArray tmp;
	char c = '\0';
	while (!atEnd())
	{
		*this >> c;
		if (c == '\0')
			break;
		tmp.append(c);
	}
	string = QString::fromLatin1(tmp);
	return *this;
}

QString GameDataStream::readString()
{
	QString string;
	readString(string);
	return string;
}

GameDataStream& GameDataStream::readString(QString& string, quint32 length)
{
	string = QString::fromLatin1((device()->read(length)));
	return *this;
}

QString GameDataStream::readString(quint32 length)
{
	return QString::fromLatin1((device()->read(length)));
}

qint64 GameDataStream::writeString(const QString& string, bool nullTerminated, qint64 length)
{
	qint64 bytesWritten = device()->write(string.toLatin1(), length == -1 ? string.size() : length);
	if (nullTerminated)
	{
		*this << '\0';
		bytesWritten++;
	}
	return bytesWritten;
}

GameDataStream& GameDataStream::readCString(char*& ptr, QString& string, bool readPtr, bool acceptNullptr)
{
	if (readPtr)
		*this >> ptr;
	if ((!acceptNullptr && ptr == nullptr)
		|| isPastEof(ptr))
		return *this;
	auto pos = device()->pos();
	seek(ptr);
	readString(string);
	seek(pos);
	return *this;
}

QString GameDataStream::readCString(char*& ptr, bool readPtr, bool acceptNullptr)
{
	if (readPtr)
		*this >> ptr;
	if ((!acceptNullptr && ptr == nullptr)
		|| isPastEof(ptr))
		return QString();
	auto pos = device()->pos();
	seek(ptr);
	QString string = readString();
	seek(pos);
	return string;
}

qint64 GameDataStream::writeCString(const char* ptr, const QString& string, bool writePtr, bool acceptNullptr)
{
	if (writePtr)
		*this << ptr;
	if (!acceptNullptr && ptr == nullptr)
		return 0;
	auto pos = device()->pos();
	seek(ptr);
	auto bytesWritten = writeString(string, true);
	device()->seek(pos);
	return bytesWritten;
}

qint64 GameDataStream::readRawData(GameDataStream& stream, quint32 length, qint64 position)
{
	if (position < -1)
		return -1;
	position != -1 ? stream.device()->seek(position) : stream.device()->seek(device()->pos());
	return stream.device()->write(device()->read(length));
}

bool GameDataStream::open(QIODeviceBase::OpenMode mode)
{
	return device()->open(mode);
}

void GameDataStream::close()
{
	device()->close();
}

qint64 GameDataStream::pos() const
{
	return device()->pos();
}

bool GameDataStream::seek(qint64 pos)
{
	return device()->seek(pos);
}

qint64 GameDataStream::size() const
{
	return device()->size();
}

bool GameDataStream::seek(const void* ptr)
{
	const quintptr tmp = reinterpret_cast<quintptr>(ptr);
	return device()->seek(static_cast<qint64>(tmp));
}

bool GameDataStream::seek(qint64 offset, SeekOrigin origin)
{
	if (origin == SeekOrigin::Begin)
		return device()->seek(offset);
	else if (origin == SeekOrigin::Current)
		return device()->seek(device()->pos() + offset);
	else // if (origin == SeekOrigin::End)
		return device()->seek(device()->size() + offset);
}

bool GameDataStream::align(qint64 alignment)
{
	if (alignment <= 0 || (alignment & (alignment - 1)) != 0)
		return false;
	return device()->seek((device()->pos() + alignment - 1) & ~(alignment - 1));
}

bool GameDataStream::alignToBitWidth()
{
	return align(bitWidthInBytes());
}

bool GameDataStream::isPastEof(const void* ptr) const
{
	return reinterpret_cast<quintptr>(ptr) >= static_cast<quintptr>(device()->size());
}

void GameDataStream::writePtr(const void* ptr)
{
	const quintptr tmp = reinterpret_cast<quintptr>(ptr);
	if (mBitWidth == BitWidth::x32)
		*this << static_cast<quint32>(tmp);
	else
		*this << static_cast<quint64>(tmp);
}
