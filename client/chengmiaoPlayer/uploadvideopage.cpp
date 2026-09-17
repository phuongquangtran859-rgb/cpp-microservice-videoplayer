#include "uploadvideopage.h"
#include "ui_uploadvideopage.h"
#include "chengmiaoplayer.h"
#include "util.h"
#include <QFileDialog>

UploadVideoPage::UploadVideoPage(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::UploadVideoPage)
{
    ui->setupUi(this);

    connect(ui->commitBtn, &QPushButton::clicked, this, &UploadVideoPage::onCommitVideoClicked);
    connect(ui->videoTitle, &QLineEdit::textChanged, this, &UploadVideoPage::onLineEditTextChanged);
    connect(ui->plainTextEdit, &QPlainTextEdit::textChanged, this, &UploadVideoPage::onPlainEditTextChanged);
    connect(ui->changeButton, &QPushButton::clicked, this, &UploadVideoPage::onChangeButtonClicked);
}

UploadVideoPage::~UploadVideoPage()
{
    delete ui;
}

void UploadVideoPage::onCommitVideoClicked()
{
    // 将页面中的视频详细上传到服务器
    // 切换回我的页面
    emit switchMyselfPage(MyselfPage);
}

void UploadVideoPage::onLineEditTextChanged(const QString &text)
{
    // 先要从wordLeft中获取最大的输入字数
    QString wordLeftText = ui->leftWord->text();
    // 6/80
    int linePos = wordLeftText.indexOf('/');
    int totalCount = wordLeftText.mid(linePos + 1).toInt();

    // 检测text中的字数是否超过wordLeft，如果没有超过，将text的长度和最大字数拼接起来
    int wordCount = text.length();
    if (wordCount <= totalCount)
    {
        ui->leftWord->setText(QString::number(wordCount) + "/" + QString::number(totalCount));
    }
    else
    {
        LOG() << "视频标题超过80个字";
        ui->leftWord->setText(text.mid(0, 80));
    }
}

void UploadVideoPage::onPlainEditTextChanged()
{
    // 获取QPlainTextEdit中的文本
    QString text = ui->plainTextEdit->toPlainText();
    int wordCount = text.length();

    // 获取最大字数
    // 10/1000
    QString leftWord = ui->briefLeftWord->text();
    int linePos = leftWord.indexOf('/');
    QString totalCount = leftWord.mid(linePos + 1);

    // 检测实际输入文本长度是否超过最大长度
    if (wordCount <= totalCount.toInt())
    {
        ui->briefLeftWord->setText(QString::number(wordCount) + "/" + totalCount);
    }
    else
    {
        ui->plainTextEdit->setPlainText(text.mid(0, totalCount.toInt()));
        // 设置滚动条一直在底部
        // textCursor: 获取当前光标的位置
        // movePosition: 移动光标的位置
        // QTextCursor::End 将光标移动到文本的末尾
        // QTextCursor::MoveAnchor 光标在移动时，光标的位置是固定的，不会创建一个选取
        QTextCursor textCursor  = ui->plainTextEdit->textCursor();
        textCursor.movePosition(QTextCursor::End, QTextCursor::MoveAnchor);
        ui->plainTextEdit->setTextCursor(textCursor);
    }
}

void UploadVideoPage::onChangeButtonClicked()
{
    QString fileName = QFileDialog::getOpenFileName(nullptr, "选择视频封面图", "", "Images (*.png *.jpg)");
    if (fileName.isEmpty())
    {
        LOG() << "用户取消封面图的选择";
        return;
    }

    QPixmap pixmap(fileName);
    pixmap = pixmap.scaled(ui->imageLabel->size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    ui->imageLabel->setPixmap(pixmap);
}

