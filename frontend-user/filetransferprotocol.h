#ifndef FILETRANSFERPROTOCOL_H
#define FILETRANSFERPROTOCOL_H

#include <QString>
#include <QByteArray>
#include <QFile>
#include <QCryptographicHash>

namespace FileTransferProtocol {

constexpr int CHUNK_SIZE = 64 * 1024;
constexpr int PROGRESS_UPDATE_INTERVAL_MS = 500;
constexpr int MAX_RETRIES = 3;

inline QString computeFileHash(const QByteArray &data)
{
    return QCryptographicHash::hash(data, QCryptographicHash::Sha256).toHex();
}

inline QString computeFileHash(const QString &filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly))
        return QString();

    QCryptographicHash hash(QCryptographicHash::Sha256);
    while (!file.atEnd()) {
        hash.addData(file.read(CHUNK_SIZE));
    }
    return hash.result().toHex();
}

inline QString formatFileSize(qint64 bytes)
{
    if (bytes < 1024)
        return QString("%1 B").arg(bytes);
    else if (bytes < 1024 * 1024)
        return QString("%1 KB").arg(bytes / 1024.0, 0, 'f', 1);
    else if (bytes < 1024 * 1024 * 1024)
        return QString("%1 MB").arg(bytes / (1024.0 * 1024.0), 0, 'f', 1);
    else
        return QString("%1 GB").arg(bytes / (1024.0 * 1024.0 * 1024.0), 0, 'f', 1);
}

inline QString formatSpeed(qint64 bytesPerSecond)
{
    return formatFileSize(bytesPerSecond) + "/s";
}

inline QString formatETA(qint64 seconds)
{
    if (seconds < 60)
        return QString("%1秒").arg(seconds);
    else if (seconds < 3600)
        return QString("%1分%2秒").arg(seconds / 60).arg(seconds % 60);
    else {
        qint64 hours = seconds / 3600;
        qint64 mins = (seconds % 3600) / 60;
        return QString("%1时%2分").arg(hours).arg(mins);
    }
}

}

#endif
