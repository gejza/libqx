#include "cbor.h"

#include <QCborStreamReader>
#include <QCborValue>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>

namespace qx {

QString dumpCborOne(QCborStreamReader& r)
{
	if (r.lastError()) {
		return r.lastError().toString();
	}
	QCborStreamReader::Type type = r.type();
	if (type == QCborStreamReader::Array) {
		QStringList sl;
		r.enterContainer();
		while (!r.lastError() && r.hasNext()) {
			sl.append(dumpCborOne(r));
			r.next();
		}
		r.leaveContainer();
		return QString('[') + sl.join(',') + ']';
	}
	if (type == QCborStreamReader::Map) {
		QStringList sl;
		r.enterContainer();
		while (!r.lastError() && r.hasNext()) {
			QString k = dumpCborOne(r);
			r.next();
			QString v = dumpCborOne(r);
			r.next();
			sl.append(QString("%1:%2").arg(k).arg(v));
		}
		r.leaveContainer();
		return QString('{') + sl.join(',') + '}';
	}
	return QString::number(type);
}

QString dumpCbor(QCborStreamReader& r)
{
	QString ret;
	while (!r.lastError() && r.hasNext()) {
		if (!ret.isEmpty()) {
			ret.append(',');
		}
		ret.append(dumpCborOne(r));
		r.next();
	}
	if (r.lastError()) {
		qWarning() << "Cbor error" << r.lastError();
	}
	return ret;
}

QString dumpCbor(const QByteArray &data)
{
	QJsonValue jsv = QCborValue::fromCbor(data).toJsonValue();
	if (jsv.isArray()) {
		return QJsonDocument(jsv.toArray()).toJson(QJsonDocument::Compact);
	}
	if (jsv.isObject()) {
		return QJsonDocument(jsv.toObject()).toJson(QJsonDocument::Compact);
	}
	return jsv.toString();
}

CborWriter::CborWriter()
	: Super(&_d)
{

}

QString CborReader::decodeString()
{
    QString result;
    auto r = Super::readString();
    while (r.status == QCborStreamReader::Ok) {
        result += r.data;
        r = Super::readString();
    }

    if (r.status == QCborStreamReader::Error) {
        // handle error condition
        result.clear();
    }
    return result;
}

QByteArray CborReader::decodeByteArray()
{
    QByteArray result;
    auto r = Super::readByteArray();
    while (r.status == QCborStreamReader::Ok) {
        result += r.data;
        r = Super::readByteArray();
    }

    if (r.status == QCborStreamReader::Error) {
        // handle error condition
        result.clear();
    }
    return result;
}

/*
 * 		// Handle some basic types
		if (type == QCborStreamReader::UnsignedInteger)
		{
			quint64 num = reader->toUnsignedInteger();
			assignUnsignedIntegerValue(num);
			reader->next();
		}
		else if (type == QCborStreamReader::NegativeInteger)
		{
			qint64 num = reader->toInteger();
			assignNegativeIntegerValue(num);
			reader->next();
		}
		else if (type == QCborStreamReader::Double)
		{
			double num = reader->toDouble();
			assignDoubleValue(num);
			reader->next();
		}
		else if (type == QCborStreamReader::String)
		{
			// Read a CBOR string, concatenating all
			// the chunks into a single string.
			QString str;
			auto r = reader->readString();
			while (r.status == QCborStreamReader::Ok)
			{
				str += r.data;
				r = reader->readString();
			}

			if (r.status == QCborStreamReader::Error)
			{
				// handle error condition
				str.clear();
			}

			// If the current key is empty, this string value is a new tag
			// Otherwise, it's a value
			if (m_currentKey.isEmpty())
			{
				m_currentKey = str;
			}
			else
			{
				assignStringValue(str);
			}
		}
		else if (type == QCborStreamReader::ByteArray)
		{
			// Read a byte array. In this example application
			// we make the simplifying assumption that the
			// byte array is a UUID as that's the only data
			// represented that way.
			QByteArray uuidArray;
			auto r = reader->readByteArray();
			while (r.status == QCborStreamReader::Ok)
			{
				uuidArray.append(r.data);
				r = reader->readByteArray();
			}
			assignUuid(QUuid(uuidArray));
		}
		else if (type == QCborStreamReader::Tag)
		{
			// Get the tag type. Strictly speaking, we don't
			// need to set the current key as "ID" here
			// as there should already have been a string
			// element beforehand to set it.
			QCborTag tag = reader->toTag();
			if (tag == QCborKnownTags::Uuid)
				m_currentKey = QString("ID");
			reader->next();
		}
		else if (type == QCborStreamReader::SimpleType)
		{
			// Handle simple types; in this example, we
			// don't do anything with Nulls and Undefined
			// CBOR values
			switch (reader->toSimpleType()) {
			case QCborSimpleType::False:
				assignBooleanValue(false);
				break;
			case QCborSimpleType::True:
				assignBooleanValue(true);
				break;
			case QCborSimpleType::Null:
			case QCborSimpleType::Undefined:
				break;
			}
			reader->next();
		}
		else if (type == QCborStreamReader::Array)
		{
			// Start of item list
			reader->enterContainer();

			// Read elements until end of array is reached
			bool ret = readCborData(reader);
			if (ret)
				reader->leaveContainer();
			else return false;
		}
		else if (type == QCborStreamReader::Map)
		{
			// Start of new inventory item
			m_currentItem = InventoryItem();
			reader->enterContainer();

			// Read elements until end of map is reached
			bool ret = readCborData(reader);
			if (ret)
				reader->leaveContainer();
			else return false;

			// Successfully created new item -- add to list
			m_itemList.push_back(m_currentItem);
		}
		else
		{
			// Ignore all other types, go to the next element
			reader->next();
		}*/

} // namespace qx
