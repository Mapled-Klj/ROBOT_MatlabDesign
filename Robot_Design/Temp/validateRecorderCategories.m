function validateRecorderCategories
projectRoot = 'C:\Users\Maple Leaf\Desktop\Robot_Matlab\Robot_Design';
modelName = 'robot_control';
try
    cd(fullfile(projectRoot, 'Temp'));
    set(0, 'DefaultFigureVisible', 'off');
    addpath(fullfile(projectRoot, 'Initialization'));
    load_system(fullfile(projectRoot, [modelName '.slx']));
    [~, config] = initializeProject([], modelName, 'load');
    % All acquisition attempts in this separate process are offline-guarded.
    config.RealTimeTargetConfig.target_ip = '';
    assignin('base', 'ProjectConfig', config);
    assignin('base', 'RUN_MODE', uint8(0));
    categories = DataRecorderModule('categories', modelName);
    assert(isequal(categories, {'Dynamic', 'Static', 'Friction'}));
    fields = {'q_real', 'dq_real', 'ddq_real', 'tau_real', 'q_cmd', 'tau_cmd'};
    for count = unique([1 min(6, numel(config.HardwareConfig.axes)) ...
            numel(config.HardwareConfig.axes)])
        fixture = config;
        fixture.HardwareConfig.axes = fixture.HardwareConfig.axes(1:count);
        for k = 1:numel(categories)
            info = DataRecorderModule('validate', modelName, fixture, categories{k});
            assert(strcmp(info.outputFolder, fullfile(config.projectRoot, ...
                config.DataRecorderConfig.output_directory, categories{k})));
            assert(strcmp(info.category, categories{k}));
            assert(isequal(info.fields, fields));
            session = struct('recorder', info, 'targetFile', 'C:\OFFLINE.DAT', ...
                'targetIp', '', 'configSnapshot', fixture);
            samples = zeros(3, info.signalCount + 1);
            samples(:, end-1) = info.schema_token;
            samples(:, end) = [42; 42.001; 42.003];
            for field = 1:numel(fields)
                columns = (field-1)*count + (1:count);
                samples(:, columns) = repmat(field*100 + (1:count), 3, 1);
            end
            recording = DataRecorderModule('decode', modelName, ...
                struct('data', samples), session);
            for field = 1:numel(fields)
                assert(isequal(recording.(fields{field})(3,:), field*100 + (1:count)));
            end
            assert(isequal(recording.t_target, samples(:,end)));
            assert(max(abs(recording.time - [0;.001;.003])) < 1e-12);
            assert(~any(isfield(recording, {'run_mode','operation_mode', ...
                'command_mode','chain_selection','controller_enable'})));
        end
        fprintf('RECORDER_CATEGORY_ALL_SIGNALS_PASS axes=%d\n', count);
    end
    expectError(@() DataRecorderModule('start', modelName), ...
        'DataRecorderModule:CategoryRequired');
    for value = {'../Static', '', 1, {'Dynamic'}}
        expectError(@() DataRecorderModule('validate', modelName, config, value{1}), ...
            'DataRecorderModule:InvalidCategory');
    end
    normalized = DataRecorderModule('validate', modelName, config, ' static ');
    assert(strcmp(normalized.category, 'Static'));
    expectError(@() DataRecorderModule('start', modelName, 'Dynamic'), ...
        'DataRecorderModule:HardwareOnly');
    assignin('base', 'RUN_MODE', uint8(1));
    expectError(@() DataRecorderModule('start', modelName, 'Static'), ...
        'DataRecorderModule:TargetIpEmpty');
    assignin('base', 'RUN_MODE', uint8(0));
    fprintf('RECORDER_CATEGORY_GUARDS_PASS_NO_TARGET_CONNECTION\n');

    ApplicationModule('open_panel', modelName);
    panel = findall(0, 'Type', 'figure', 'Name', ...
        ['Robot Application Panel - ' modelName]);
    assert(numel(panel) == 1);
    handles = guidata(panel);
    stop(handles.timer);
    assert(get(handles.recordCategoryPopup, 'Value') == 1);
    assert(strcmp(get(handles.recordStartButton, 'Enable'), 'off'));
    assert(strcmp(get(handles.recordCategoryPopup, 'Enable'), 'on'));
    % UI state only; do not invoke the Hardware callback, update, or target APIs.
    set(handles.runModePopup, 'Value', 2);
    refresh = get(handles.recordCategoryPopup, 'Callback');
    refresh(handles.recordCategoryPopup, []);
    assert(strcmp(get(handles.recordStartButton, 'Enable'), 'off'));
    for k = 1:numel(categories)
        set(handles.recordCategoryPopup, 'Value', k+1);
        refresh(handles.recordCategoryPopup, []);
        assert(strcmp(get(handles.recordStartButton, 'Enable'), 'on'));
    end
    fprintf('RECORDER_CATEGORY_PANEL_SELECTION_PASS\n');

    % A recovered session must retain its original category and destination.
    fixtureDirectory = fullfile(projectRoot, 'Temp', 'RecorderCategoryValidation');
    if exist(fixtureDirectory, 'dir') ~= 7, mkdir(fixtureDirectory); end
    session_info = struct('modelName', modelName, 'targetName', 'offline', ...
        'targetIp', '', 'targetFile', 'C:\OFFLINE.DAT', ...
        'localFile', '', 'scopeNumber', 1, 'recorder', normalized, ...
        'configSnapshot', config, 'hostCreatedAt', datestr(now,31));
    fixtureFile = fullfile(fixtureDirectory, 'static_session.mat');
    save(fixtureFile, 'session_info');
    DataRecorderModule('recover', modelName, fixtureFile);
    ApplicationModule('close_panel', modelName);
    ApplicationModule('open_panel', modelName);
    panel = findall(0, 'Type', 'figure', 'Name', ...
        ['Robot Application Panel - ' modelName]);
    handles = guidata(panel);
    stop(handles.timer);
    assert(get(handles.recordCategoryPopup, 'Value') == 3);
    assert(strcmp(get(handles.recordCategoryPopup, 'Enable'), 'off'));
    assert(strcmp(get(handles.recordStopButton, 'Enable'), 'on'));
    refresh = get(handles.recordCategoryPopup, 'Callback');
    set(handles.recordCategoryPopup, 'Value', 4);
    refresh(handles.recordCategoryPopup, []);
    assert(get(handles.recordCategoryPopup, 'Value') == 3);
    key = ['RobotDataRecorder_' matlab.lang.makeValidName(modelName)];
    state = DataRecorderModule('status', modelName);
    state.phase = 'pending';
    setappdata(0, key, state);
    set(handles.recordCategoryPopup, 'Value', 4);
    refresh(handles.recordCategoryPopup, []);
    assert(strcmp(get(handles.recordCategoryPopup, 'Enable'), 'on'));
    assert(strcmp(get(handles.recordStartButton, 'Enable'), 'off'));
    state = DataRecorderModule('save', modelName); % empty IP guard, no connection
    assert(strcmp(state.phase, 'pending'));
    assert(strcmp(state.info.localFile, fixtureFile));
    assert(strcmp(state.info.recorder.category, 'Static'));
    assert(strcmp(state.info.recorder.outputFolder, normalized.outputFolder));
    fprintf('RECORDER_CATEGORY_RECOVERY_PENDING_PATH_PASS\n');
    rmappdata(0, key);

    % Records made before category support remain decodable and recoverable.
    legacy = DataRecorderModule('validate', modelName, config);
    session_info.recorder = legacy;
    legacyFile = fullfile(fixtureDirectory, 'legacy_session.mat');
    save(legacyFile, 'session_info');
    ApplicationModule('close_panel', modelName);
    DataRecorderModule('recover', modelName, legacyFile);
    ApplicationModule('open_panel', modelName);
    panel = findall(0, 'Type', 'figure', 'Name', ...
        ['Robot Application Panel - ' modelName]);
    handles = guidata(panel);
    stop(handles.timer);
    assert(strcmp(get(handles.recordCategoryPopup, 'Enable'), 'off'));
    state = DataRecorderModule('status', modelName);
    assert(strcmp(state.info.localFile, legacyFile));
    rmappdata(0, key);
    set(handles.runModePopup, 'Value', 1);
    set(handles.recordCategoryPopup, 'Value', 2);
    refresh = get(handles.recordCategoryPopup, 'Callback');
    refresh(handles.recordCategoryPopup, []);
    set(panel, 'PaperPositionMode', 'auto');
    print(panel, fullfile(projectRoot,'Temp','RecorderCategoryPanel.png'), '-dpng', '-r96');
    ApplicationModule('close_panel', modelName);
    close_system(modelName, 0); % no SLX save or topology changes
    fprintf('RECORDER_CATEGORY_LEGACY_COMPATIBILITY_PASS\n');
    fprintf('RECORDER_CATEGORIES_ALL_TESTS_PASS\n');
    exit(0);
catch caught
    fprintf(2, '%s\n', getReport(caught, 'extended', 'hyperlinks', 'off'));
    fprintf(2, 'RECORDER_CATEGORIES_TEST_FAILED\n');
    exit(1);
end
end

function expectError(action, identifier)
try
    action();
catch caught
    assert(strcmp(caught.identifier, identifier), ...
        'Expected %s, got %s: %s', identifier, caught.identifier, caught.message);
    return;
end
error('Expected error did not occur: %s', identifier);
end
