#include "report.h"
#include <QDateTime>

Report::Report(const std::string& title, std::time_t date) : title(title), date(date) {}

const std::string& Report::getTitle() const {
    return title;
}
std::time_t Report::getDate() const {
    return date;
}
std::string Report::getDisplayTime() const {

    QDateTime dateTime = QDateTime::fromSecsSinceEpoch(getDate());
    QString dateStr = dateTime.toString("dd.MM.yyyy HH:mm");
    return dateStr.toStdString();
}