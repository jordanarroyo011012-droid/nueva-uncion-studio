// SPDX-License-Identifier: GPL-2.0-or-later
#include "OBSBasic.hpp"
#include "OBSProjector.hpp"
#include "OBSBasicStatusBar.hpp"

#include <QDateTime>
#include <QTabBar>
#include <QStackedWidget>
#include <QMenu>
#include <QPlainTextEdit>
#include <QTimer>
#include <QToolBar>
#include <QToolButton>

static QIcon airIcon(const QString &name)
{
	return QIcon(":/res/images/air-" + name + ".svg");
}

void OBSBasic::ApplyAirShiftLayout()
{
	auto *cfg = App()->GetUserConfig();
	if (!config_has_user_value(cfg, "BasicWindow", "AirShiftPrevious")) {
		config_set_string(cfg, "BasicWindow", "AirShiftPrevious", saveState().toBase64().constData());
		config_set_bool(cfg, "BasicWindow", "AirShiftStudioMode", IsPreviewProgramMode());
	}

	SetPreviewProgramMode(true);
	QList<QDockWidget *> row{ui->scenesDock, ui->sourcesDock, ui->mixerDock, activityDock.data()};
	for (auto *dock : row) {
		removeDockWidget(dock);
		addDockWidget(Qt::BottomDockWidgetArea, dock);
		dock->setFloating(false);
		dock->show();
	}
	ui->transitionsDock->setFloating(false);
	tabifyDockWidget(ui->mixerDock, ui->transitionsDock);
	ui->transitionsDock->show();
	ui->mixerDock->raise();
	addDockWidget(Qt::RightDockWidgetArea, controlsDock);
	controlsDock->setFloating(false);
	controlsDock->show();
	resizeDocks(row, {220, 235, 250, 310}, Qt::Horizontal);
	resizeDocks({controlsDock.data()}, {220}, Qt::Horizontal);
	resizeDocks({activityDock.data()}, {std::max(175, height() / 3)}, Qt::Vertical);
}

void OBSBasic::CreateAirShiftWorkspace()
{
	auto *cfg = App()->GetUserConfig();
	auto *top = new QToolBar("AirShift Studio", this);
	top->setObjectName("studioHeader");
	top->setMovable(false);
	addToolBar(Qt::TopToolBarArea, top);
	auto *logo = new QLabel(top);
	logo->setPixmap(QIcon(":/res/images/obs.png").pixmap(44, 44));
	top->addWidget(logo);
	auto *brand = new QLabel("<b>AirShift <span style='color:#00cfff'>Studio</span></b><br>"
				 "<small>Broadcast &amp; Production</small>", top);
	brand->setObjectName("studioBrand");
	brand->setToolTip("Professional Broadcasting. Without Limits.");
	top->addWidget(brand);
	top->addSeparator();

	auto *production = new QToolButton(top);
	production->setObjectName("airProduction");
	production->setText(QTStr("Air.Live"));
	production->setIcon(airIcon("stream"));
	production->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
	production->setPopupMode(QToolButton::MenuButtonPopup);
	auto *layouts = new QMenu(production);
	layouts->addAction(QTStr("Air.Live"), this, &OBSBasic::ApplyAirShiftLayout);
	layouts->addAction(QTStr("NU.Restore"), this, [this, cfg] {
		const char *saved = config_get_string(cfg, "BasicWindow", "AirShiftPrevious");
		if (saved && restoreState(QByteArray::fromBase64(saved))) {
			SetPreviewProgramMode(config_get_bool(cfg, "BasicWindow", "AirShiftStudioMode"));
			config_remove_value(cfg, "BasicWindow", "AirShiftPrevious");
		}
	});
	production->setMenu(layouts);
	connect(production, &QToolButton::clicked, this, &OBSBasic::ApplyAirShiftLayout);
	top->addWidget(production);
	auto addTop = [top](const char *label, const char *icon) {
		auto *button = new QPushButton(airIcon(icon), QTStr(label), top);
		top->addWidget(button);
		return button;
	};
	connect(addTop("Air.Recordings", "media"), &QPushButton::clicked, this, &OBSBasic::on_actionShow_Recordings_triggered);
	auto *replays = addTop("Air.Replays", "record");
	auto *replayMenu = new QMenu(replays);
	replays->setMenu(replayMenu);
	connect(replayMenu, &QMenu::aboutToShow, this, [this, replayMenu] {
		replayMenu->clear();
		auto *toggle = replayMenu->addAction(QTStr(ReplayBufferActive() ? "Basic.Main.StopReplayBuffer" :
										 "Basic.Main.StartReplayBuffer"), this, &OBSBasic::ReplayBufferActionTriggered);
		toggle->setEnabled(outputHandler && outputHandler->replayBuffer);
		replayMenu->addAction(QTStr("Air.SaveReplay"), this, &OBSBasic::ReplayBufferSave)->setEnabled(ReplayBufferActive());
		replayMenu->addAction(QTStr("Settings"), this, [this] { OpenAirShiftSettings("replay"); });
	});
	connect(addTop("Air.Multiview", "scenes"), &QPushButton::clicked, this, &OBSBasic::openMultiviewWindow);
	auto *mode = addTop("Basic.TogglePreviewProgramMode", "studio");
	mode->setCheckable(true);
	connect(mode, &QPushButton::clicked, this, &OBSBasic::TogglePreviewProgramMode);
	connect(this, &OBSBasic::PreviewProgramModeChanged, mode, &QPushButton::setChecked);

	auto *rail = new QToolBar(QTStr("Air.Navigation"), this);
	rail->setObjectName("airRail");
	rail->setMovable(false);
	rail->setIconSize(QSize(22, 22));
	addToolBar(Qt::LeftToolBarArea, rail);
	auto *expand = rail->addAction(airIcon("expand"), QTStr("Air.Navigation"));
	expand->setCheckable(true);
	connect(expand, &QAction::toggled, rail, [rail, cfg](bool compact) {
		rail->setToolButtonStyle(compact ? Qt::ToolButtonIconOnly : Qt::ToolButtonTextUnderIcon);
		config_set_bool(cfg, "BasicWindow", "AirCompact", compact);
	});
	rail->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
	expand->setChecked(config_get_bool(cfg, "BasicWindow", "AirCompact"));
	rail->addAction(airIcon("studio"), QTStr("Air.Studio"), this, &OBSBasic::ApplyAirShiftLayout);
	rail->addAction(airIcon("stream"), QTStr("Air.Stream"), this, [this] { OpenAirShiftSettings("stream"); });
	rail->addAction(airIcon("record"), QTStr("Air.Record"), this, [this] { OpenAirShiftSettings("record"); });
	rail->addAction(airIcon("media"), QTStr("Air.Media"), ui->actionAddSource, &QAction::trigger);
	rail->addAction(airIcon("scenes"), QTStr("Basic.Main.Scenes"), this, [this] {
		ui->scenesDock->show();
		ui->scenesDock->raise();
		ui->scenes->setFocus();
	});
	rail->addAction(airIcon("settings"), QTStr("Settings"), this, &OBSBasic::on_action_Settings_triggered);

	auto *tools = new QToolBar(QTStr("Air.Live"), this);
	tools->setObjectName("airTools");
	tools->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
	tools->setMovable(false);
	tools->setIconSize(QSize(16, 16));
	ui->verticalLayout->insertWidget(0, tools);
	tools->addAction(airIcon("studio"), QTStr("Air.Live"), this, &OBSBasic::ApplyAirShiftLayout);
	auto *editor = tools->addAction(airIcon("scenes"), QTStr("Air.Editor"), ui->actionEditTransform, &QAction::trigger);
	editor->setEnabled(ui->actionEditTransform->isEnabled());
	connect(ui->actionEditTransform, &QAction::enabledChanged, editor, &QAction::setEnabled);
	tools->addAction(airIcon("media"), QTStr("Air.Graphics"), ui->actionAddSource, &QAction::trigger);
	tools->addAction(airIcon("settings"), QTStr("Air.Audio"), this, &OBSBasic::on_actionAdvAudioProperties_triggered);

		auto *previewTools = new QHBoxLayout();
	auto *picker = new QComboBox(ui->previewContainer);
	picker->setModel(ui->scenes->model());
	picker->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
	picker->setAccessibleName(QTStr("Basic.Main.Scenes"));
	connect(ui->scenes, &QListWidget::currentRowChanged, picker, &QComboBox::setCurrentIndex);
	connect(picker, &QComboBox::activated, this, [this](int row) { ui->scenes->setCurrentRow(row); });
	auto *previewTitle = new QLabel("<span style='color:#00C853'>●</span>  " + QTStr("Air.Preview"), ui->previewContainer);
	previewTools->addWidget(previewTitle);
	previewTools->addWidget(picker, 1);
	auto *full = new QPushButton(airIcon("full"), QString(), ui->previewContainer);
	full->setToolTip(QTStr("Air.Full"));
	connect(full, &QPushButton::clicked, this, [this] {
		OpenProjector(nullptr, int(QGuiApplication::screens().indexOf(screen())), ProjectorType::Preview);
	});
	previewTools->addWidget(full);
	ui->previewTextLayout->insertLayout(0, previewTools);
	ui->previewTextLayout->setContentsMargins(2, 2, 2, 2);

	ui->scenesToolbar->addAction(airIcon("scenes"), QTStr("Duplicate"), this, &OBSBasic::DuplicateSelectedScene);
	auto *controls = controlsDock->widget();
	controlsDock->setWindowTitle(QTStr("Air.Controls"));
	auto addSettings = [this, controls](const char *label, const QString &section) {
		auto *button = new QPushButton(airIcon("settings"), QTStr(label), controls);
		controls->layout()->addWidget(button);
		connect(button, &QPushButton::clicked, this, [this, section] { OpenAirShiftSettings(section); });
	};
	addSettings("Air.Output", "output");
	addSettings("Air.StreamSettings", "stream");
	addSettings("Air.RecordSettings", "record");
	auto *state = new QLabel(controls);
	state->setTextFormat(Qt::RichText);
	state->setObjectName("airState");
	controls->layout()->addWidget(state);
	auto *footer = new QLabel(ui->statusbar);
	ui->statusbar->addPermanentWidget(footer);

	activityDock = new QDockWidget(QTStr("Air.Activity"), this);
	activityDock->setObjectName("airActivity");
	auto *panel = new QWidget(activityDock);
	auto *layout = new QVBoxLayout(panel);
	layout->setContentsMargins(3, 3, 3, 3);
	auto *filters = new QTabBar(panel);
	filters->setExpanding(false);
	filters->addTab(QTStr("Air.All"));
	filters->addTab(QTStr("Air.Stream"));
	filters->addTab(QTStr("Air.Record"));
	filters->addTab(QTStr("Air.System"));
	auto *pages = new QStackedWidget(panel);
	QList<QPlainTextEdit *> history;
	for (int i = 0; i < filters->count(); ++i) {
		auto *view = new QPlainTextEdit(pages);
		view->setReadOnly(true);
		view->setMaximumBlockCount(160);
		view->setLineWrapMode(QPlainTextEdit::NoWrap);
		pages->addWidget(view);
		history << view;
	}
	connect(filters, &QTabBar::currentChanged, pages, &QStackedWidget::setCurrentIndex);
	auto *logButton = new QPushButton(QTStr("Air.Log"), panel);
	connect(logButton, &QPushButton::clicked, this, &OBSBasic::on_actionViewCurrentLog_triggered);
	layout->addWidget(filters);
	layout->addWidget(pages);
	layout->addWidget(logButton);
	activityDock->setWidget(panel);
	addDockWidget(Qt::BottomDockWidgetArea, activityDock);
	ui->menuDocks->addAction(activityDock->toggleViewAction());
	auto append = [history](int channel, const QString &message) {
		QString line = QTime::currentTime().toString("HH:mm:ss  ") + message;
		history[0]->appendPlainText(line);
		if (channel)
			history[channel]->appendPlainText(line);
	};
	connect(App(), &OBSApp::logLineAdded, pages, [append](int level, const QString &entry) {
		if (level <= LOG_WARNING)
			append(3, entry.trimmed().left(240));
	});
	connect(ui->scenes, &QListWidget::currentTextChanged, pages, [append](const QString &name) {
		if (!name.isEmpty())
			append(0, QTStr("Basic.Main.Scenes") + " · " + name);
	});
	connect(this, &OBSBasic::PreviewProgramModeChanged, pages, [append](bool active) {
		append(3, QTStr("Basic.TogglePreviewProgramMode") + (active ? " · ON" : " · OFF"));
	});
	connect(this, &OBSBasic::RecordingStarted, pages, [append] { append(2, "REC ●"); });
	connect(this, &OBSBasic::RecordingStopped, pages, [append] { append(2, "REC ■"); });
	connect(this, &OBSBasic::RecordingPaused, pages, [append] { append(2, "REC ‖"); });
	connect(this, &OBSBasic::RecordingUnpaused, pages, [append] { append(2, "REC ▶"); });
	connect(this, &OBSBasic::StreamingStarted, pages, [append] { append(1, "LIVE"); });
	connect(this, &OBSBasic::StreamingStopped, pages, [append] { append(1, "OFFLINE"); });

	auto *timer = new QTimer(this);
	connect(timer, &QTimer::timeout, this, [state, footer] {
		const bool live = obs_frontend_streaming_active();
		const bool rec = obs_frontend_recording_active();
		const bool paused = rec && obs_frontend_recording_paused();
		state->setText(QString(live ? "<b style='color:#00C853'>● LIVE</b>" : "○ OFFLINE") +
			       " &nbsp; " + (paused ? "REC ‖" : rec ? "<b style='color:#E91E46'>● REC</b>" : "○ REC"));
		obs_video_info info{};
		if (obs_get_video_info(&info))
			footer->setText(QString("  %1    %2 × %3    RAM %4 MB  ").arg(live ? "LIVE" : "OFFLINE")
				.arg(info.output_width).arg(info.output_height).arg(os_get_proc_resident_size() / 1048576));
	});
	timer->start(1000);
}
