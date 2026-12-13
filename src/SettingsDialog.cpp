#include "SettingsDialog.h"
#include "ResourceManager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QCheckBox>
#include <QSpinBox>
#include <QComboBox>
#include <QListWidget>
#include <QTimeEdit>
#include <QPushButton>
#include <QTabWidget>
#include <QFormLayout>
#include <QGroupBox>
#include <QStyle>
#include <QMessageBox>
#include <QLocale>
#include <QSlider>
#include <QSettings>
#include <QDir>
#include <QDebug>

/**
 * Copyright (C) 2026 Samer Merhj <mjosak7@gmail.com>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Affero General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU Affero General Public License for more details.
 *
 * You should have received a copy of the GNU Affero General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Settings"));
    resize(550, 700);
    setMinimumSize(500, 600);

    initUI();
    loadSettings();     // ← بعد initUI (حتى تكون القوائم جاهزة)
}


void SettingsDialog::initUI()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QTabWidget *tabs = new QTabWidget(this);
    mainLayout->addWidget(tabs);

    // ================= تبويب 1: الحفظ =================
    QWidget *saveTab = new QWidget();
    QVBoxLayout *saveLayout = new QVBoxLayout(saveTab);

    autoSaveCheck = new QCheckBox(tr("Enable automatic news saving"));
    autoSaveCheck->setStyleSheet("font-weight: bold; font-size: 14px;");
    saveLayout->addWidget(autoSaveCheck);

    QFormLayout *saveForm = new QFormLayout();
    autoSaveCountSpin = new QSpinBox();
    autoSaveCountSpin->setRange(5, 500);
    autoSaveCountSpin->setValue(100);
    autoSaveCountSpin->setSuffix(tr(" articles"));
    saveForm->addRow(tr("Daily save limit:"), autoSaveCountSpin);

    retentionSpin = new QSpinBox();
    retentionSpin->setRange(1, 365);
    retentionSpin->setValue(30);
    retentionSpin->setSuffix(tr(" days"));
    saveForm->addRow(tr("Keep news for:"), retentionSpin);

    saveLayout->addLayout(saveForm);
    saveLayout->addStretch();
    tabs->addTab(saveTab, tr("Save"));

    // ================= تبويب 2: التصفية =================
    QWidget *filterTab = new QWidget();
    QVBoxLayout *filterLayout = new QVBoxLayout(filterTab);

    deduplicateCheck = new QCheckBox(tr("Filter similar news while saving"));
    deduplicateCheck->setStyleSheet("font-weight: bold; font-size: 14px;");
    filterLayout->addWidget(deduplicateCheck);

    QFormLayout *filterForm = new QFormLayout();
    maxMagazineSpin = new QSpinBox();
    maxMagazineSpin->setRange(10, 200);
    maxMagazineSpin->setValue(30);
    filterForm->addRow(tr("Max articles in magazine:"), maxMagazineSpin);
    filterLayout->addLayout(filterForm);
    filterLayout->addStretch();
    tabs->addTab(filterTab, tr("Filter"));

    // ================= تبويب 3: التحديث =================
    QWidget *updateTab = new QWidget();
    QVBoxLayout *updateLayout = new QVBoxLayout(updateTab);
    QFormLayout *updateForm = new QFormLayout();

    foregroundCombo = new QComboBox();
    foregroundCombo->addItem(tr("Every 5 minutes"), 5);
    foregroundCombo->addItem(tr("Every 15 minutes"), 15);
    foregroundCombo->addItem(tr("Every 30 minutes"), 30);
    foregroundCombo->addItem(tr("Every hour"), 60);
    updateForm->addRow(tr("Update news (window open):"), foregroundCombo);

    backgroundCombo = new QComboBox();
    backgroundCombo->addItem(tr("Off"), 0);
    backgroundCombo->addItem(tr("Every 30 minutes"), 30);
    backgroundCombo->addItem(tr("Every hour"), 60);
    backgroundCombo->addItem(tr("Every 2 hours"), 120);
    updateForm->addRow(tr("Update news (background):"), backgroundCombo);

    cycleSpin = new QSpinBox();
    cycleSpin->setRange(10, 300);
    cycleSpin->setValue(30);
    cycleSpin->setSuffix(tr(" seconds"));
    updateForm->addRow(tr("Auto-cycle sources every:"), cycleSpin);

    updateLayout->addLayout(updateForm);
    updateLayout->addStretch();
    tabs->addTab(updateTab, tr("Updates"));

    // ================= تبويب 4: أوقات المجلة =================
    QWidget *magTab = new QWidget();
    QVBoxLayout *magLayout = new QVBoxLayout(magTab);

    QLabel *timeTitle = new QLabel(tr("Magazine display times:"));
    timeTitle->setStyleSheet("font-weight: bold;");
    magLayout->addWidget(timeTitle);

    timeListWidget = new QListWidget();
    magLayout->addWidget(timeListWidget);

    QHBoxLayout *timeAddLayout = new QHBoxLayout();
    timeEdit = new QTimeEdit(QTime::currentTime());
    timeEdit->setDisplayFormat("HH:mm");
    timeAddLayout->addWidget(timeEdit);

    QPushButton *addBtn = new QPushButton(tr("Add"));
    connect(addBtn, &QPushButton::clicked, this, &SettingsDialog::addTime);
    timeAddLayout->addWidget(addBtn);

    QPushButton *removeBtn = new QPushButton(tr("Remove selected"));
    connect(removeBtn, &QPushButton::clicked, this,
            &SettingsDialog::removeSelectedTime);
    timeAddLayout->addWidget(removeBtn);

    magLayout->addLayout(timeAddLayout);
    magLayout->addStretch();
    tabs->addTab(magTab, tr("Magazine Times"));

    // ================= تبويب 5: اللغة =================
    QWidget *langTab = new QWidget();
    QVBoxLayout *langLayout = new QVBoxLayout(langTab);

    QLabel *langTitle = new QLabel(tr("Choose application language:"));
    langTitle->setStyleSheet("font-weight: bold;");
    langLayout->addWidget(langTitle);

    languageCombo = new QComboBox();
    languageCombo->addItem(tr("Arabic"), "ar");
    languageCombo->addItem("English", "en");
    languageCombo->addItem("Français", "fr");
    languageCombo->addItem("Русский", "ru");
    languageCombo->addItem("中文", "zh");
    langLayout->addWidget(languageCombo);

    QLabel *noteLabel = new QLabel(tr(
        "Note: The application must be restarted for the language change "
        "to take effect."));
    noteLabel->setWordWrap(true);
    noteLabel->setStyleSheet("color: #e67e22; font-size: 12px; padding: 10px;");
    langLayout->addWidget(noteLabel);
    langLayout->addStretch();
    tabs->addTab(langTab, tr("Language"));

    // ================= تبويب 6: الصوت (أُعيد بناؤه) =================
    QWidget *voiceTab = new QWidget();
    QVBoxLayout *voiceLayout = new QVBoxLayout(voiceTab);

    voiceEnabledCheck = new QCheckBox(tr("Enable voice reading of news ticker"));
    voiceEnabledCheck->setStyleSheet("font-weight: bold; font-size: 14px;");
    voiceLayout->addWidget(voiceEnabledCheck);

    // --- اختيار المحرّك ---
    QFormLayout *voiceForm = new QFormLayout();

    m_voiceEngineCombo = new QComboBox();
    m_voiceEngineCombo->addItem(tr("eSpeak-ng (Fast, lightweight)"), "espeak");
    m_voiceEngineCombo->addItem(tr("Piper TTS (Neural, natural)"),  "piper");
    voiceForm->addRow(tr("Voice engine:"), m_voiceEngineCombo);

    // --- صوت eSpeak ---
    espeakTypeCombo = new QComboBox();
    espeakTypeCombo->addItem(tr("👨 رجل عادي"),              "ar");
    espeakTypeCombo->addItem(tr("👨 رجل بصوت عميق"),         "ar+m1");
    espeakTypeCombo->addItem(tr("👨 رجل شاب"),               "ar+m2");
    espeakTypeCombo->addItem(tr("👨 رجل بصوت متعب هادئ"),    "ar+m3");
    espeakTypeCombo->addItem(tr("👩 امرأة عادية"),           "ar+f1");
    espeakTypeCombo->addItem(tr("👩 امرأة هادئة"),           "ar+f2");
    espeakTypeCombo->addItem(tr("👩 امرأة شابة"),            "ar+f3");
    espeakTypeCombo->addItem(tr("🤖 روبوت"),                 "ar+m4");
    espeakTypeCombo->addItem(tr("👴 عجوز (صوت مُبحوح)"),     "ar+croak");
    espeakTypeCombo->addItem(tr("🤫 هامس"),                  "ar+whisper");
    voiceForm->addRow(tr("eSpeak voice:"), espeakTypeCombo);

    // --- نموذج Piper: يمتلئ من ~/rsss/voices/*.onnx ---
    piperModelLabel = new QLabel(tr("Piper model:"));
    piperModelCombo = new QComboBox();

    QDir voicesDir(ResourceManager::getVoicesPath());
    QStringList models = voicesDir.entryList({"*.onnx"}, QDir::Files, QDir::Name);
    for (const QString &m : models) {
        // نتأكد من وجود ملف .json المقابل
        QString full = voicesDir.absoluteFilePath(m);
        if (QFile::exists(full + ".json"))
            piperModelCombo->addItem(m, full);
    }
    if (piperModelCombo->count() == 0) {
        piperModelCombo->addItem(tr("(no models found)"), QString());
        piperModelCombo->setEnabled(false);
    }
    voiceForm->addRow(piperModelLabel, piperModelCombo);

    voiceLayout->addLayout(voiceForm);

    // ✨ تفعيل التشكيل (Piper فقط)
    tashkeelCheck = new QCheckBox(tr("✨ تفعيل التشكيل التلقائي (Piper فقط)"));
    tashkeelCheck->setToolTip(tr(
        "يضيف الحركات تلقائيًا للنص العربي قبل النطق\n"
        "يحسّن دقة النطق لكن يزيد استهلاك المعالج قليلًا"));
    voiceLayout->addWidget(tashkeelCheck);

    // --- سرعة القراءة ---
    QLabel *speedLabel = new QLabel(tr("Speed (words per minute):"));
    speedLabel->setStyleSheet("font-weight: bold; margin-top: 10px;");
    voiceLayout->addWidget(speedLabel);

    QHBoxLayout *speedLayout = new QHBoxLayout();
    voiceSpeedSlider = new QSlider(Qt::Horizontal);
    voiceSpeedSlider->setRange(80, 450);
    voiceSpeedSlider->setValue(150);
    connect(voiceSpeedSlider, &QSlider::valueChanged,
            this, &SettingsDialog::onVoiceSpeedChanged);
    speedLayout->addWidget(voiceSpeedSlider);

    voiceSpeedValueLabel = new QLabel("150");
    voiceSpeedValueLabel->setFixedWidth(50);
    voiceSpeedValueLabel->setAlignment(Qt::AlignCenter);
    voiceSpeedValueLabel->setStyleSheet(
        "font-weight: bold; background: #ecf0f1; padding: 3px; border-radius: 4px;");
    speedLayout->addWidget(voiceSpeedValueLabel);
    voiceLayout->addLayout(speedLayout);

    // --- النبرة ---
    QLabel *pitchLabel = new QLabel(tr("Pitch (0 – 99):"));
    pitchLabel->setStyleSheet("font-weight: bold; margin-top: 10px;");
    voiceLayout->addWidget(pitchLabel);

    QHBoxLayout *pitchLayout = new QHBoxLayout();
    voicePitchSlider = new QSlider(Qt::Horizontal);
    voicePitchSlider->setRange(0, 99);
    voicePitchSlider->setValue(50);
    connect(voicePitchSlider, &QSlider::valueChanged,
            this, &SettingsDialog::onVoicePitchChanged);
    pitchLayout->addWidget(voicePitchSlider);

    voicePitchValueLabel = new QLabel("50");
    voicePitchValueLabel->setFixedWidth(50);
    voicePitchValueLabel->setAlignment(Qt::AlignCenter);
    voicePitchValueLabel->setStyleSheet(
        "font-weight: bold; background: #ecf0f1; padding: 3px; border-radius: 4px;");
    pitchLayout->addWidget(voicePitchValueLabel);
    voiceLayout->addLayout(pitchLayout);

    // --- مستوى الصوت ---
    QLabel *volumeLabel = new QLabel(tr("Volume (0 – 200):"));
    volumeLabel->setStyleSheet("font-weight: bold; margin-top: 10px;");
    voiceLayout->addWidget(volumeLabel);

    QHBoxLayout *volumeLayout = new QHBoxLayout();
    voiceVolumeSlider = new QSlider(Qt::Horizontal);
    voiceVolumeSlider->setRange(0, 200);
    voiceVolumeSlider->setValue(100);
    connect(voiceVolumeSlider, &QSlider::valueChanged,
            this, &SettingsDialog::onVoiceVolumeChanged);
    volumeLayout->addWidget(voiceVolumeSlider);

    voiceVolumeValueLabel = new QLabel("100");
    voiceVolumeValueLabel->setFixedWidth(50);
    voiceVolumeValueLabel->setAlignment(Qt::AlignCenter);
    voiceVolumeValueLabel->setStyleSheet(
        "font-weight: bold; background: #ecf0f1; padding: 3px; border-radius: 4px;");
    volumeLayout->addWidget(voiceVolumeValueLabel);
    voiceLayout->addLayout(volumeLayout);

    // --- ملاحظة ---
    QLabel *voiceNote = new QLabel(tr(
        "💡 ملاحظة:\n"
        "• eSpeak-ng: يتطلب تثبيت espeak-ng\n"
        "• Piper: يتطلب وجود نموذج .onnx في ~/rsss/voices/"));
    voiceNote->setWordWrap(true);
    voiceNote->setStyleSheet(
        "color: #7f8c8d; font-size: 11px; padding: 10px; "
        "background: #f8f9fa; border-radius: 4px;");
    voiceLayout->addWidget(voiceNote);

    voiceLayout->addStretch();
    tabs->addTab(voiceTab, tr("Voice"));

    // ============================================================
    // إظهار/إخفاء Piper حسب المحرّك
    // ============================================================
    auto updateEngineVisibility = [this](int) {
        bool isPiper = (m_voiceEngineCombo->currentData().toString() == "piper");
        piperModelLabel->setVisible(isPiper);
        piperModelCombo->setVisible(isPiper);
        espeakTypeCombo->setVisible(!isPiper);
        tashkeelCheck->setVisible(isPiper);        // ← أضف هذا
    };
    connect(m_voiceEngineCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, updateEngineVisibility);

    // ============================================================
    // أزرار الموافقة
    // ============================================================
    QHBoxLayout *btnLayout = new QHBoxLayout();
    btnLayout->addStretch();

    QPushButton *applyBtn = new QPushButton(tr("Apply"));
    connect(applyBtn, &QPushButton::clicked, this, &SettingsDialog::applySettings);
    btnLayout->addWidget(applyBtn);

    QPushButton *okBtn = new QPushButton(tr("OK"));
    okBtn->setStyleSheet("font-weight: bold;");
    connect(okBtn, &QPushButton::clicked, this, [this]() {
        saveSettings();
        accept();
    });
    btnLayout->addWidget(okBtn);

    QPushButton *cancelBtn = new QPushButton(tr("Cancel"));
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    btnLayout->addWidget(cancelBtn);

    mainLayout->addLayout(btnLayout);
}




void SettingsDialog::loadSettings()
{
    QSettings s("MyCompany", "RSSReader");

    autoSaveCheck->setChecked(s.value("autoSaveEnabled", false).toBool());
    autoSaveCountSpin->setValue(s.value("dailySaveLimit", 100).toInt());
    retentionSpin->setValue(s.value("retentionDays", 30).toInt());
    deduplicateCheck->setChecked(s.value("deduplicateOnSave", false).toBool());
    maxMagazineSpin->setValue(s.value("maxMagazineArticles", 30).toInt());

    int fg = s.value("updateIntervalForeground", 30).toInt();
    int idx = foregroundCombo->findData(fg);
    if (idx != -1) foregroundCombo->setCurrentIndex(idx);

    int bg = s.value("updateIntervalBackground", 30).toInt();
    idx = backgroundCombo->findData(bg);
    if (idx != -1) backgroundCombo->setCurrentIndex(idx);

    cycleSpin->setValue(s.value("sourceCycleInterval", 30).toInt());

    // أوقات المجلة
    QStringList timesStr = s.value("magazine_times", QStringList()).toStringList();
    times.clear();
    for (const QString &t : timesStr) {
        QTime time = QTime::fromString(t, "HH:mm");
        if (time.isValid()) times.append(time);
    }
    timeListWidget->clear();
    for (const QTime &t : times)
        timeListWidget->addItem(t.toString("HH:mm"));

    // اللغة
    QString savedLang = s.value("language", "").toString();
    if (savedLang.isEmpty())
        savedLang = QLocale::system().name().left(2);
    int langIdx = languageCombo->findData(savedLang);
    if (langIdx == -1) langIdx = languageCombo->findData("en");
    if (langIdx != -1) languageCombo->setCurrentIndex(langIdx);

    // ========== الصوت ==========
    voiceEnabledCheck->setChecked(s.value("voiceEnabled", false).toBool());

    // المحرّك
    QString engine = s.value("voice_engine", "espeak").toString();
    int engIdx = m_voiceEngineCombo->findData(engine);
    if (engIdx != -1) m_voiceEngineCombo->setCurrentIndex(engIdx);

    // eSpeak
    QString espeakCode = s.value("voice/espeak_code", "ar+m3").toString();
    int espIdx = espeakTypeCombo->findData(espeakCode);
    if (espIdx != -1) espeakTypeCombo->setCurrentIndex(espIdx);

    // Piper
    QString piperPath = s.value("voice/piper_model").toString();
    if (!piperPath.isEmpty()) {
        int pIdx = piperModelCombo->findData(piperPath);
        if (pIdx != -1) piperModelCombo->setCurrentIndex(pIdx);
    }

    voiceSpeedSlider->setValue(s.value("voiceSpeed", 150).toInt());
    voicePitchSlider->setValue(s.value("voicePitch", 50).toInt());
    voiceVolumeSlider->setValue(s.value("voiceVolume", 100).toInt());

    voiceSpeedValueLabel->setText(QString::number(voiceSpeedSlider->value()));
    voicePitchValueLabel->setText(QString::number(voicePitchSlider->value()));
    voiceVolumeValueLabel->setText(QString::number(voiceVolumeSlider->value()));

    // فعّل/عطّل الرؤية حسب المحرّك الحالي
    bool isPiper = (m_voiceEngineCombo->currentData().toString() == "piper");
    piperModelLabel->setVisible(isPiper);
    piperModelCombo->setVisible(isPiper);
    espeakTypeCombo->setVisible(!isPiper);
     // ✨ التشكيل
    tashkeelCheck->setChecked(s.value("voice/tashkeel", true).toBool());
    
}

void SettingsDialog::saveSettings()
{
    QSettings s("MyCompany", "RSSReader");

    s.setValue("autoSaveEnabled",       autoSaveCheck->isChecked());
    s.setValue("dailySaveLimit",        autoSaveCountSpin->value());
    s.setValue("retentionDays",         retentionSpin->value());
    s.setValue("deduplicateOnSave",     deduplicateCheck->isChecked());
    s.setValue("maxMagazineArticles",   maxMagazineSpin->value());
    s.setValue("updateIntervalForeground", foregroundCombo->currentData().toInt());
    s.setValue("updateIntervalBackground", backgroundCombo->currentData().toInt());
    s.setValue("sourceCycleInterval",   cycleSpin->value());

    QStringList timesStr;
    for (const QTime &t : times)
        timesStr << t.toString("HH:mm");
    s.setValue("magazine_times", timesStr);

    s.setValue("language", languageCombo->currentData().toString());

    // ========== الصوت ==========
    s.setValue("voiceEnabled", voiceEnabledCheck->isChecked());
    s.setValue("voice_engine", m_voiceEngineCombo->currentData().toString());
    s.setValue("voice/espeak_code",
               espeakTypeCombo->currentData().toString());
    s.setValue("voice/piper_model",
               piperModelCombo->currentData().toString());
    s.setValue("voice/tashkeel", tashkeelCheck->isChecked()); 
    s.setValue("voiceSpeed",  voiceSpeedSlider->value());
    s.setValue("voicePitch",  voicePitchSlider->value());
    s.setValue("voiceVolume", voiceVolumeSlider->value());

    s.sync();

    qDebug() << "✅ Settings saved. Engine ="
             << m_voiceEngineCombo->currentData().toString();
}
void SettingsDialog::applySettings()
{
    saveSettings();
}

void SettingsDialog::addTime()
{
    QTime t = timeEdit->time();
    if (!times.contains(t)) {
        times.append(t);
        timeListWidget->addItem(t.toString("HH:mm"));
    }
}

void SettingsDialog::removeSelectedTime()
{
    int row = timeListWidget->currentRow();
    if (row >= 0) {
        delete timeListWidget->takeItem(row);
        times.removeAt(row);
    }
}


// ============================================================
// 🔥 دوال تحديث قيم الصوت
// ============================================================

void SettingsDialog::onVoiceSpeedChanged(int value)
{
    voiceSpeedValueLabel->setText(QString::number(value));
}

void SettingsDialog::onVoicePitchChanged(int value)
{
    voicePitchValueLabel->setText(QString::number(value));
}

void SettingsDialog::onVoiceVolumeChanged(int value)
{
    voiceVolumeValueLabel->setText(QString::number(value));
}


bool SettingsDialog::autoSaveEnabled() const        { return autoSaveCheck->isChecked(); }
int  SettingsDialog::autoSaveCount() const          { return autoSaveCountSpin->value(); }
int  SettingsDialog::retentionDays() const          { return retentionSpin->value(); }
bool SettingsDialog::deduplicateOnSave() const      { return deduplicateCheck->isChecked(); }
int  SettingsDialog::maxMagazineArticles() const    { return maxMagazineSpin->value(); }
int  SettingsDialog::updateIntervalForeground() const { return foregroundCombo->currentData().toInt(); }
int  SettingsDialog::updateIntervalBackground() const { return backgroundCombo->currentData().toInt(); }
int  SettingsDialog::sourceCycleInterval() const    { return cycleSpin->value(); }
QList<QTime> SettingsDialog::magazineTimes() const  { return times; }

bool    SettingsDialog::voiceEnabled() const { return voiceEnabledCheck->isChecked(); }
int     SettingsDialog::voiceSpeed()   const { return voiceSpeedSlider->value(); }
int     SettingsDialog::voicePitch()   const { return voicePitchSlider->value(); }
int     SettingsDialog::voiceVolume()  const { return voiceVolumeSlider->value(); }
QString SettingsDialog::voiceEngine()  const { return m_voiceEngineCombo->currentData().toString(); }
QString SettingsDialog::voiceType()    const { return espeakTypeCombo->currentData().toString(); }
QString SettingsDialog::piperModel()   const { return piperModelCombo->currentData().toString(); }
