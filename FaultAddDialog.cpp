#include "FaultAddDialog.h"
#include "ui_FaultAddDialog.h"
#include <QMessageBox>
#include <QDoubleValidator>

FaultAddDialog::FaultAddDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::FaultAddDialog)
    , m_isValid(false)
{
    ui->setupUi(this); // 初始化UI

    // 窗口配置
    this->setWindowTitle("新增故障");       // 窗口标题
    this->setFixedSize(550, 650);          // 固定窗口大小（防止拉伸变形）
    this->setModal(true);                  // 模态窗口（阻塞父窗口操作）

    // 初始化输入校验（里程只能输入数字+小数点）
    QDoubleValidator *mileageValidator = new QDoubleValidator(0.0, 999999.99, 2, this);
    mileageValidator->setNotation(QDoubleValidator::StandardNotation);
    ui->editMileage->setValidator(mileageValidator);

    // 绑定按钮点击事件（与UI中的按钮对象名关联）
    connect(ui->btnSave, &QPushButton::clicked, this, &FaultAddDialog::onBtnSaveClicked);
    connect(ui->btnCancel, &QPushButton::clicked, this, &FaultAddDialog::onBtnCancelClicked);
}

FaultAddDialog::~FaultAddDialog()
{
    delete ui; // 释放UI对象
}

// 加载下拉框数据（车型/故障类型/故障状态）
void FaultAddDialog::loadComboData()
{
    QSqlDatabase db = DBHelper::getInstance()->getDatabase();
    if (!db.isOpen()) {
        QMessageBox::warning(this, "警告", "数据库连接失败，无法加载下拉框数据！");
        return;
    }

    // ---------------------- 1. 加载车型下拉框 ----------------------
    QSqlQuery modelQuery(db);
    modelQuery.exec(R"(
        SELECT id, CONCAT(brand, '-', series, '(', model_year, ')') AS model_name
        FROM vehicle_model
        WHERE 1=1
        ORDER BY brand, series
    )");
    ui->comboModel->clear(); // 清空原有数据
    while (modelQuery.next()) {
        int id = modelQuery.value("id").toInt();
        QString name = modelQuery.value("model_name").toString();
        ui->comboModel->addItem(name, id); // 显示名称，存储ID（关键）
    }
    if (ui->comboModel->count() == 0) {
        ui->comboModel->addItem("暂无车型数据", -1);
        ui->comboModel->setEnabled(false); // 无数据时禁用
    }

    // ---------------------- 2. 加载故障类型下拉框 ----------------------
    QSqlQuery typeQuery(db);
    typeQuery.exec(R"(
        SELECT id, type_name
        FROM fault_type
        WHERE is_valid=1
        ORDER BY parent_id, sort
    )");
    ui->comboType->clear();
    while (typeQuery.next()) {
        int id = typeQuery.value("id").toInt();
        QString name = typeQuery.value("type_name").toString();
        ui->comboType->addItem(name, id);
    }
    if (ui->comboType->count() == 0) {
        ui->comboType->addItem("暂无故障类型数据", -1);
        ui->comboType->setEnabled(false);
    }

    // ---------------------- 3. 加载故障状态下拉框 ----------------------
    QSqlQuery statusQuery(db);
    statusQuery.exec(R"(
        SELECT id, status_name
        FROM fault_status
        WHERE is_valid=1
        ORDER BY sort
    )");
    ui->comboStatus->clear();
    while (statusQuery.next()) {
        int id = statusQuery.value("id").toInt();
        QString name = statusQuery.value("status_name").toString();
        ui->comboStatus->addItem(name, id);
    }
    // 默认选中「待排查」状态
    for (int i = 0; i < ui->comboStatus->count(); ++i) {
        if (ui->comboStatus->itemText(i) == "待排查") {
            ui->comboStatus->setCurrentIndex(i);
            break;
        }
    }

    // 初始化发生时间为当前时间
    ui->dtEditOccur->setDateTime(QDateTime::currentDateTime());
}

// 输入数据校验（必填项+格式检查）
bool FaultAddDialog::validateInput()
{
    // 1. 校验车型（必填）
    if (ui->comboModel->currentData().toInt() <= 0) {
        QMessageBox::warning(this, "输入错误", "请选择有效车型！");
        ui->comboModel->setFocus();
        return false;
    }

    // 2. 校验故障类型（必填）
    if (ui->comboType->currentData().toInt() <= 0) {
        QMessageBox::warning(this, "输入错误", "请选择有效故障类型！");
        ui->comboType->setFocus();
        return false;
    }

    // 3. 校验故障状态（必填）
    if (ui->comboStatus->currentData().toInt() <= 0) {
        QMessageBox::warning(this, "输入错误", "请选择有效故障状态！");
        ui->comboStatus->setFocus();
        return false;
    }

    // 4. 校验故障描述（必填，非空）
    QString desc = ui->textDesc->toPlainText().trimmed();
    if (desc.isEmpty()) {
        QMessageBox::warning(this, "输入错误", "故障描述不能为空！");
        ui->textDesc->setFocus();
        return false;
    }

    // 5. 校验里程（可选，但格式需正确）
    QString mileageStr = ui->editMileage->text().trimmed();
    if (!mileageStr.isEmpty()) {
        bool ok;
        double mileage = mileageStr.toDouble(&ok);
        if (!ok || mileage < 0) {
            QMessageBox::warning(this, "输入错误", "发生里程请输入非负数字（如：1234.56）！");
            ui->editMileage->setFocus();
            return false;
        }
    }

    // 所有校验通过
    return true;
}

// 保存按钮点击事件
void FaultAddDialog::onBtnSaveClicked()
{
    // 第一步：输入校验
    if (!validateInput()) {
        m_isValid = false;
        return;
    }

    // 第二步：封装故障信息到 m_faultInfo
    m_faultInfo.vehicleModelId = ui->comboModel->currentData().toInt();
    m_faultInfo.faultTypeId = ui->comboType->currentData().toInt();
    m_faultInfo.faultStatusId = ui->comboStatus->currentData().toInt();
    m_faultInfo.faultDesc = ui->textDesc->toPlainText().trimmed();
    m_faultInfo.faultReason = ui->textReason->toPlainText().trimmed();
    m_faultInfo.solution = ui->textSolution->toPlainText().trimmed();
    m_faultInfo.occurMileage = ui->editMileage->text().trimmed().toDouble();
    m_faultInfo.occurTime = ui->dtEditOccur->dateTime();
    m_faultInfo.reporter = ui->editReporter->text().trimmed();
    m_faultInfo.handler = ui->editHandler->text().trimmed();
    m_faultInfo.remark = ui->textRemark->toPlainText().trimmed(); // 若有备注控件

    // 第三步：标记数据有效，关闭弹窗（返回 Accepted）
    m_isValid = true;
    this->accept(); // 触发 exec() 返回 QDialog::Accepted
}

// 取消按钮点击事件
void FaultAddDialog::onBtnCancelClicked()
{
    m_isValid = false;
    this->reject(); // 触发 exec() 返回 QDialog::Rejected
}

// 对外接口：获取用户输入的故障信息
FaultInfo FaultAddDialog::getFaultInfo() const
{
    // 仅当数据有效时返回，否则返回空对象
    if (m_isValid) {
        return m_faultInfo;
    } else {
        return FaultInfo(); // 空的故障信息
    }
}
