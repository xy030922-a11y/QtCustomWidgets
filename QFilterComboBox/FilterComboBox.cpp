/**
 * @file FilterComboBox.cpp
 * @brief 实现由 QCompleter 提供子串匹配的可搜索下拉框。
 *        Implements a searchable combo box with substring matching from QCompleter.
 */

#include "FilterComboBox.hpp"

#include <QCompleter>
#include <QLineEdit>
#include <QSignalBlocker>

QFilterComboBox::QFilterComboBox(QWidget *parent)
    : QComboBox(parent)
{
    // QComboBox 只有在可编辑模式下才会创建可供用户输入搜索词的 QLineEdit。
    // Editable mode provides the QLineEdit into which the user types a search term.
    setEditable(true);

    // 同一个字符串模型同时供组合框的完整下拉列表和补全候选窗口使用。
    // The same string model supplies both the combo box's full list and completion candidates.
    m_sourceModel = new QStringListModel(this);
    setModel(m_sourceModel);

    // 初始状态不自动选中第一个项目，避免编辑框被项目文本提前填充。
    // Start without an automatic first-row selection so the editor remains empty.
    setCurrentIndex(-1);

    // QCompleter 自行执行不区分大小写的任意位置子串匹配。它的弹窗不会取得焦点，
    // 并会把普通按键转发回组合框，因此候选列表显示时仍可连续输入。
    // QCompleter performs case-insensitive substring matching itself. Its popup does not take
    // focus and forwards ordinary keys to the combo box, allowing uninterrupted typing.
    auto *filterCompleter = new QCompleter(m_sourceModel, this);
    filterCompleter->setCaseSensitivity(Qt::CaseInsensitive);
    filterCompleter->setFilterMode(Qt::MatchContains);
    filterCompleter->setCompletionMode(QCompleter::PopupCompletion);
    setCompleter(filterCompleter);
}

void QFilterComboBox::setItems(const QStringList &items)
{
    // 替换模型会引发索引和编辑文本联动；阻塞信号后统一建立确定的空搜索状态。
    // Replacing the model can couple index and editor changes; block signals while creating
    // one deterministic empty-search state.
    const QSignalBlocker blocker(lineEdit());

    completer()->setCompletionPrefix(QString());
    m_sourceModel->setStringList(items);
    setCurrentIndex(-1);
    lineEdit()->clear();
}

void QFilterComboBox::addItem(const QString &item)
{
    // 复用批量实现，确保单项与多项追加具有完全相同的状态保持语义。
    // Reuse the batch implementation so single and multiple appends preserve state identically.
    addItems(QStringList{item});
}

void QFilterComboBox::addItems(const QStringList &items)
{
    // 空输入是严格的无操作：不修改模型、搜索文本或选择状态。
    // An empty input is a strict no-op: model, search text, and selection remain untouched.
    if (items.isEmpty()) {
        return;
    }

    QLineEdit *editor = lineEdit();
    const QString filterText = editor->text();
    const bool hadSelection = currentIndex() >= 0;

    // 插入行时 QComboBox 可能更新当前索引和编辑框；在过渡期间阻塞文本信号。
    // QComboBox may update its current index and editor while rows are inserted; block editor
    // text signals during that transition.
    const QSignalBlocker blocker(editor);

    // 直接向字符串模型尾部插入并保持调用者给出的顺序。
    // Insert directly at the string-model tail in caller-supplied order.
    const int firstRow = m_sourceModel->rowCount();
    const int itemCount = static_cast<int>(items.size());
    m_sourceModel->insertRows(firstRow, itemCount);
    for (int offset = 0; offset < itemCount; ++offset) {
        m_sourceModel->setData(m_sourceModel->index(firstRow + offset), items.at(offset));
    }

    // 若追加前没有选择项目，则防止第一个新项目被 Qt 自动选中。
    // If nothing was selected before the append, prevent Qt from auto-selecting the first row.
    if (!hadSelection) {
        setCurrentIndex(-1);
    }

    // 模型通知可能改写编辑框；最后恢复活动搜索词。补全器会用该搜索词匹配新项目。
    // Model notifications may rewrite the editor; restore the active query so the completer
    // can apply it to newly added items.
    editor->setText(filterText);
    completer()->setCompletionPrefix(filterText);
}

void QFilterComboBox::clear()
{
    // 将补全前缀、源数据、选择和编辑器作为一次逻辑操作重置。
    // Reset the completion prefix, source data, selection, and editor as one logical operation.
    const QSignalBlocker blocker(lineEdit());

    completer()->setCompletionPrefix(QString());
    m_sourceModel->setStringList(QStringList());
    setCurrentIndex(-1);
    lineEdit()->clear();
}
