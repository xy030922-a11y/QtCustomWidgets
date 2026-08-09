/**
 * @file exampleFilterComboBox.cpp
 * @brief 演示 QFilterComboBox 的创建、填充、过滤、追加和清空操作。
 *        Demonstrates creating, populating, filtering, appending to, and clearing
 *        a QFilterComboBox.
 */

#include "FilterComboBox.hpp"

#include <QApplication>
#include <QLabel>
#include <QPushButton>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

int main(int argc, char *argv[])
{
    QApplication application(argc, argv);

    // 创建顶层示例窗口和垂直布局。Qt 的父子关系会负责释放其中的所有控件。
    // Create the top-level example window and a vertical layout. Qt parent ownership
    // releases all child widgets automatically.
    QWidget window;
    window.setWindowTitle(QStringLiteral("QFilterComboBox 使用示例 / Example"));
    window.resize(460, 230);

    auto *layout = new QVBoxLayout(&window);
    auto *instructionLabel = new QLabel(
        QStringLiteral("请输入省级行政区，例如“川”或 sh。\n"
                       "Type a provincial-level region, for example \"川\" or \"sh\"."),
        &window);
    layout->addWidget(instructionLabel);

    // setItems() 一次性设置完整数据源；输入内容后会实时执行大小写无关的子串过滤。
    // setItems() supplies the complete data source. Typing performs a live,
    // case-insensitive substring filter.
    auto *filterComboBox = new QFilterComboBox(&window);
    filterComboBox->setPlaceholderText(
        QStringLiteral("输入省级行政区关键字 / Type a region to filter"));
    filterComboBox->setItems({QStringLiteral("北京市 / Beijing"),
                              QStringLiteral("天津市 / Tianjin"),
                              QStringLiteral("河北省 / Hebei"),
                              QStringLiteral("山西省 / Shanxi"),
                              QStringLiteral("内蒙古自治区 / Inner Mongolia"),
                              QStringLiteral("辽宁省 / Liaoning"),
                              QStringLiteral("吉林省 / Jilin"),
                              QStringLiteral("黑龙江省 / Heilongjiang"),
                              QStringLiteral("上海市 / Shanghai"),
                              QStringLiteral("江苏省 / Jiangsu"),
                              QStringLiteral("浙江省 / Zhejiang"),
                              QStringLiteral("安徽省 / Anhui"),
                              QStringLiteral("福建省 / Fujian"),
                              QStringLiteral("江西省 / Jiangxi"),
                              QStringLiteral("山东省 / Shandong"),
                              QStringLiteral("河南省 / Henan"),
                              QStringLiteral("湖北省 / Hubei"),
                              QStringLiteral("湖南省 / Hunan"),
                              QStringLiteral("广东省 / Guangdong"),
                              QStringLiteral("广西壮族自治区 / Guangxi"),
                              QStringLiteral("海南省 / Hainan"),
                              QStringLiteral("重庆市 / Chongqing"),
                              QStringLiteral("四川省 / Sichuan"),
                              QStringLiteral("贵州省 / Guizhou"),
                              QStringLiteral("云南省 / Yunnan"),
                              QStringLiteral("西藏自治区 / Tibet"),
                              QStringLiteral("陕西省 / Shaanxi"),
                              QStringLiteral("甘肃省 / Gansu"),
                              QStringLiteral("青海省 / Qinghai"),
                              QStringLiteral("宁夏回族自治区 / Ningxia"),
                              QStringLiteral("新疆维吾尔自治区 / Xinjiang"),
                              QStringLiteral("台湾省 / Taiwan"),
                              QStringLiteral("香港特别行政区 / Hong Kong SAR"),
                              QStringLiteral("澳门特别行政区 / Macao SAR")});
    layout->addWidget(filterComboBox);

    // currentTextChanged 同时覆盖用户输入和列表选择，便于观察控件的当前文本状态。
    // currentTextChanged covers both typed input and list selection, making the current
    // editor state easy to observe.
    auto *currentTextLabel = new QLabel(
        QStringLiteral("当前文本 / Current text: <空 / empty>"), &window);
    layout->addWidget(currentTextLabel);
    QObject::connect(filterComboBox, &QComboBox::currentTextChanged,
                     currentTextLabel, [currentTextLabel](const QString &text) {
                         currentTextLabel->setText(
                             QStringLiteral("当前文本 / Current text: %1")
                                 .arg(text.isEmpty()
                                          ? QStringLiteral("<空 / empty>")
                                          : text));
                     });

    // 该按钮演示：活动过滤条件存在时，后来追加的项目也会立即接受相同过滤规则。
    // This button demonstrates that newly appended rows immediately obey any active filter.
    auto *addButton = new QPushButton(
        QStringLiteral("追加“苏州 / Suzhou” / Add item"), &window);
    layout->addWidget(addButton);
    QObject::connect(addButton, &QPushButton::clicked, filterComboBox,
                     [filterComboBox, addButton] {
                         filterComboBox->addItem(QStringLiteral("苏州 / Suzhou"));
                         addButton->setEnabled(false);
                         addButton->setText(
                             QStringLiteral("已追加 / Item added"));
                     });

    // clear() 会同时清除所有源项目、当前过滤文本以及选择状态。
    // clear() removes all source items together with the current query and selection.
    auto *clearButton = new QPushButton(
        QStringLiteral("清空全部项目 / Clear all items"), &window);
    layout->addWidget(clearButton);
    QObject::connect(clearButton, &QPushButton::clicked,
                     filterComboBox, &QFilterComboBox::clear);

    window.show();

    // 正常运行时窗口会一直保持打开。自动化验证可传入 --auto-close，让程序在
    // 1 秒后正常退出，从而确认事件循环、窗口和控件均能成功创建。
    // In normal use the window remains open. Automated verification may pass --auto-close
    // to exit normally after one second, proving that the event loop, window, and widget
    // were all created successfully.
    if (application.arguments().contains(QStringLiteral("--auto-close"))) {
        QTimer::singleShot(1000, &application, &QCoreApplication::quit);
    }

    return application.exec();
}
