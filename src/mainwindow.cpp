#include "../mainwindow.h"

MainWindow::MainWindow(QObject *parent)
    : QObject{parent} {
}

void MainWindow::openFile() {
    qInfo("Hello im have been clicked");
}


void MainWindow::openClipInfo() {

    

}



// void MainWindow::openFile(const QString &fileName)
// {
//     // QFileDialog fileDialog(this, tr("Open Document"), m_currentDir.absolutePath());
//     // fileDialog.setOptions(QFileDialog::DontUseNativeDialog);
//     // while (fileDialog.exec() == QDialog::Accepted
//     //        && !openFile(fileDialog.selectedFiles().constFirst())) {
//     //        }
//
//     // auto *file = new QFile(fileName);
//     // if (!file->exists()) {
//     //     delete file;
//     //     return false;
//     // }
//     //
//     // QFileInfo fileInfo(*file);
//     // m_currentDir = fileInfo.dir();
//     //
//     // return true;
// }
