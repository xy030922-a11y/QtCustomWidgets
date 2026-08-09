/**
 * @file testFilterComboBox.cpp
 * @brief 使用 Qt Test 验证 QFilterComboBox 的公开行为和关键状态保持规则。
 *        Uses Qt Test to verify QFilterComboBox's public behavior and state guarantees.
 */

#include "FilterComboBox.hpp"

#include <QAbstractItemView>
#include <QCompleter>
#include <QLineEdit>
#include <QtTest>

/**
 * @brief QFilterComboBox 的自动化测试集合。Automated test suite for QFilterComboBox.
 *
 * 每个 private slot 都会由 Qt Test 自动发现并在独立控件实例上运行，从而避免
 * 测试之间共享过滤文本、模型项目或选择状态。
 *
 * Qt Test discovers every private slot automatically. Each test constructs its own
 * widget so filter text, model contents, and selection state cannot leak between tests.
 */
class TestFilterComboBox : public QObject
{
    Q_OBJECT

private:
    /**
     * @brief 按组合框模型顺序提取全部源项目。
     *        Extracts all source items in combo-box model order.
     */
    static QStringList comboItems(const QFilterComboBox &comboBox)
    {
        QStringList items;
        for (int index = 0; index < comboBox.count(); ++index) {
            items.append(comboBox.itemText(index));
        }
        return items;
    }

    /** 按候选窗口顺序提取当前匹配项。Extracts current completion candidates in order. */
    static QStringList completionItems(const QFilterComboBox &comboBox)
    {
        const QAbstractItemModel *model = comboBox.completer()->completionModel();
        QStringList items;
        for (int row = 0; row < model->rowCount(); ++row) {
            items.append(model->data(model->index(row, 0), Qt::DisplayRole).toString());
        }
        return items;
    }

private slots:
    /** 验证构造函数建立可编辑状态、字符串模型、补全器和无默认选择的空列表。
     *  Verifies editable state, string model, completer, empty list, and no selection. */
    void constructorInitializesEmptyEditableComboBox()
    {
        QFilterComboBox comboBox;

        QVERIFY(comboBox.isEditable());
        QVERIFY(comboBox.lineEdit() != nullptr);
        QVERIFY(qobject_cast<QStringListModel *>(comboBox.model()) != nullptr);
        QVERIFY(comboBox.completer() != nullptr);
        QCOMPARE(comboBox.completer()->caseSensitivity(), Qt::CaseInsensitive);
        QCOMPARE(comboBox.completer()->filterMode(), Qt::MatchFlags(Qt::MatchContains));
        QCOMPARE(comboBox.completer()->completionMode(), QCompleter::PopupCompletion);
        QCOMPARE(comboBox.count(), 0);
        QCOMPARE(comboBox.currentIndex(), -1);
    }

    /** 验证弹出过滤结果后编辑框仍保有焦点，可连续输入多个字符。
     *  Verifies the editor keeps focus after opening filtered results so typing can continue. */
    void typingKeepsLineEditFocused()
    {
        QFilterComboBox comboBox;
        comboBox.setItems({QStringLiteral("Alpha"), QStringLiteral("Alpine"),
                           QStringLiteral("Beta")});
        comboBox.resize(240, comboBox.sizeHint().height());
        comboBox.show();
        QVERIFY(QTest::qWaitForWindowExposed(&comboBox));

        QLineEdit *editor = comboBox.lineEdit();
        editor->setFocus();
        QTRY_VERIFY(editor->hasFocus());

        QTest::keyClicks(editor, QStringLiteral("a"));
        QTRY_VERIFY(comboBox.completer()->popup()->isVisible());

        // Windows 上弹窗会抓取键盘。把后续按键直接交给弹窗，验证 QCompleter 会将其
        // 转发回组合框的编辑器，而不需要用户再次点击 QLineEdit。
        // The popup grabs the keyboard on Windows. Deliver subsequent keys to it to verify that
        // QCompleter forwards them to the editor without requiring another click.
        QTest::keyClicks(comboBox.completer()->popup(), QStringLiteral("lp"));
        QTRY_VERIFY(editor->hasFocus());

        QCOMPARE(editor->text(), QStringLiteral("alp"));
        QCOMPARE(comboItems(comboBox),
                 QStringList({QStringLiteral("Alpha"), QStringLiteral("Alpine"),
                              QStringLiteral("Beta")}));
        QCOMPARE(completionItems(comboBox),
                 QStringList({QStringLiteral("Alpha"), QStringLiteral("Alpine")}));
    }

    /** 验证 setItems() 是“整体替换”而非追加，并且会重置编辑器和选择。
     *  Verifies setItems() replaces rather than appends and resets editor/selection state. */
    void setItemsReplacesExistingItems()
    {
        QFilterComboBox comboBox;

        comboBox.setItems({QStringLiteral("Alpha"), QStringLiteral("Beta")});
        QCOMPARE(comboItems(comboBox),
                 QStringList({QStringLiteral("Alpha"), QStringLiteral("Beta")}));
        QCOMPARE(comboBox.lineEdit()->text(), QString());

        comboBox.setItems({QStringLiteral("Gamma")});
        QCOMPARE(comboItems(comboBox), QStringList({QStringLiteral("Gamma")}));
        QCOMPARE(comboBox.currentIndex(), -1);
    }

    /** 验证连续单项追加不会覆盖已有数据。Verifies repeated single appends retain old data. */
    void addItemAppendsItsText()
    {
        QFilterComboBox comboBox;

        comboBox.addItem(QStringLiteral("First"));
        comboBox.addItem(QStringLiteral("Second"));

        QCOMPARE(comboItems(comboBox),
                 QStringList({QStringLiteral("First"), QStringLiteral("Second")}));
    }

    /** 验证批量追加保持输入顺序，且空列表是无操作。
     *  Verifies batch appends preserve input order and an empty list is a no-op. */
    void addItemsPreservesOrder()
    {
        QFilterComboBox comboBox;
        comboBox.setItems({QStringLiteral("Existing")});

        comboBox.addItems(
            {QStringLiteral("First added"), QStringLiteral("Second added")});
        comboBox.addItems({});

        QCOMPARE(comboItems(comboBox),
                 QStringList({QStringLiteral("Existing"), QStringLiteral("First added"),
                              QStringLiteral("Second added")}));
    }

    /** 验证 clear() 同时清除源数据、过滤词和选择。
     *  Verifies clear() removes source data, the filter query, and the selection together. */
    void clearRemovesItemsAndSearchText()
    {
        QFilterComboBox comboBox;
        comboBox.setItems({QStringLiteral("Alpha"), QStringLiteral("Beta")});
        comboBox.lineEdit()->setText(QStringLiteral("alp"));

        comboBox.clear();

        QCOMPARE(comboBox.count(), 0);
        QCOMPARE(comboBox.currentIndex(), -1);
        QCOMPARE(comboBox.lineEdit()->text(), QString());
    }

    /**
     * @brief 为过滤测试提供多组输入与期望结果。
     *        Supplies multiple input/expected-result rows to the filtering test.
     *
     * 数据覆盖大小写差异、首部/中部/尾部子串、无结果和空查询。
     * Rows cover case differences, prefix/middle/suffix substrings, no match, and empty input.
     */
    void filteringIsCaseInsensitiveAndUsesSubstrings_data()
    {
        QTest::addColumn<QString>("query");
        QTest::addColumn<QStringList>("expectedItems");

        QTest::newRow("case insensitive")
            << QStringLiteral("ALP")
            << QStringList({QStringLiteral("Alpha"), QStringLiteral("alphabet")});
        QTest::newRow("middle substring")
            << QStringLiteral("amm") << QStringList({QStringLiteral("Gamma")});
        QTest::newRow("end substring")
            << QStringLiteral("TA") << QStringList({QStringLiteral("BETA")});
        QTest::newRow("single match")
            << QStringLiteral("apple") << QStringList({QStringLiteral("Pineapple")});
        QTest::newRow("no match") << QStringLiteral("missing") << QStringList();
        QTest::newRow("empty query")
            << QString()
            << QStringList({QStringLiteral("Alpha"), QStringLiteral("alphabet"),
                            QStringLiteral("BETA"), QStringLiteral("Gamma"),
                            QStringLiteral("Pineapple")});
    }

    /** 验证每组查询的补全候选，并确保设置查询不会改写编辑框文本。
     *  Checks completion candidates for each query without rewriting the editor text. */
    void filteringIsCaseInsensitiveAndUsesSubstrings()
    {
        QFETCH(QString, query);
        QFETCH(QStringList, expectedItems);

        QFilterComboBox comboBox;
        comboBox.setItems({QStringLiteral("Alpha"), QStringLiteral("alphabet"),
                           QStringLiteral("BETA"), QStringLiteral("Gamma"),
                           QStringLiteral("Pineapple")});

        comboBox.lineEdit()->setText(query);
        comboBox.completer()->setCompletionPrefix(query);

        QCOMPARE(completionItems(comboBox), expectedItems);
        QCOMPARE(comboBox.count(), 5);
        QCOMPARE(comboBox.lineEdit()->text(), query);
    }

    /** 验证删除搜索词会重新显示所有源项目且顺序不变。
     *  Verifies clearing the query restores every source item in its original order. */
    void clearingSearchRestoresAllItems()
    {
        QFilterComboBox comboBox;
        const QStringList items = {QStringLiteral("Alpha"), QStringLiteral("Beta"),
                                   QStringLiteral("Gamma")};
        comboBox.setItems(items);
        comboBox.lineEdit()->setText(QStringLiteral("alp"));
        comboBox.completer()->setCompletionPrefix(QStringLiteral("alp"));
        QCOMPARE(completionItems(comboBox), QStringList({QStringLiteral("Alpha")}));

        comboBox.lineEdit()->clear();
        comboBox.completer()->setCompletionPrefix(QString());

        QCOMPARE(completionItems(comboBox), items);
    }

    /** 验证活动过滤器也会立即应用于稍后追加的项目，并保留搜索文本。
     *  Verifies an active filter applies to later appends while preserving the query text. */
    void addedItemsRespectTheActiveFilter()
    {
        QFilterComboBox comboBox;
        comboBox.setItems({QStringLiteral("Alpha"), QStringLiteral("Beta")});
        comboBox.lineEdit()->setText(QStringLiteral("alp"));
        comboBox.completer()->setCompletionPrefix(QStringLiteral("alp"));

        comboBox.addItems({QStringLiteral("Alpine"), QStringLiteral("Delta")});

        QCOMPARE(comboItems(comboBox),
                 QStringList({QStringLiteral("Alpha"), QStringLiteral("Beta"),
                              QStringLiteral("Alpine"), QStringLiteral("Delta")}));
        QCOMPARE(completionItems(comboBox),
                 QStringList({QStringLiteral("Alpha"), QStringLiteral("Alpine")}));
        QCOMPARE(comboBox.lineEdit()->text(), QStringLiteral("alp"));
    }
};

// 生成 QApplication 和测试入口；Widgets 控件测试必须使用 QApplication。
// Generate QApplication and the test entry point; widget tests require QApplication.
QTEST_MAIN(TestFilterComboBox)

// CMake AUTOMOC 会处理该包含项并生成 TestFilterComboBox 的元对象代码。
// CMake AUTOMOC processes this include and generates TestFilterComboBox's meta-object code.
#include "testFilterComboBox.moc"
