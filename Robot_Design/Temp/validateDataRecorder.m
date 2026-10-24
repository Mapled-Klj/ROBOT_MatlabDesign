function validateDataRecorder
projectRoot = 'C:\Users\Maple Leaf\Desktop\Robot_Matlab\Robot_Design';
modelName = 'robot_control';
try
    cd(fullfile(projectRoot, 'Temp'));
    addpath(fullfile(projectRoot, 'Initialization'));
    load_system(fullfile(projectRoot, [modelName '.slx']));
    [RobotModel, ProjectConfig] = initializeProject([], modelName, 'load'); %#ok<ASGLU>
    assert(isfield(ProjectConfig, 'DataRecorderConfig'));
    info = DataRecorderModule('apply', modelName, ProjectConfig);
    save_system(modelName); % persist the new module before running tests
    fprintf('RECORDER_SAVED: new subsystem and source files saved.\n');
    assert(numel(info.axisNames) == numel(ProjectConfig.HardwareConfig.axes));
    scopePath = [modelName '/DataRecorder/Target File Scope'];
    assert(strcmp(get_param(scopePath, 'autostart'), 'off'));
    assert(strcmp(get_param(scopePath, 'autorestart'), 'on'));
    assert(strcmp(get_param(scopePath, 'scopetype'), 'File'));
    assert(strcmp(get_param(scopePath, 'interleave'), 'DataRecorderConfig.decimation'));
    recorderPorts = get_param([modelName '/DataRecorder'], 'PortHandles');
    assert(numel(recorderPorts.Inport) == 6);
    expectedFields = {'q_real','dq_real','ddq_real','tau_real','q_cmd','tau_cmd'};
    assert(isequal(info.fields, expectedFields));
    assert(info.signalCount == 6*numel(ProjectConfig.HardwareConfig.axes)+1);
    for k = 1:numel(recorderPorts.Inport)
        assert(get_param(recorderPorts.Inport(k), 'Line') ~= -1);
    end
    fprintf('RECORDER_TOPOLOGY_PASS\n');
    % Synthetic records verify actual timestamps, all-axis samples,
    % padding removal, corruption detection, and variable axis counts.
    axisCount = numel(ProjectConfig.HardwareConfig.axes);
    for count = unique([1 min(6, axisCount) axisCount])
        fixture = ProjectConfig;
        fixture.HardwareConfig.axes = fixture.HardwareConfig.axes(1:count);
        fixtureInfo = DataRecorderModule('validate', modelName, fixture);
        session = struct('recorder', fixtureInfo, 'targetFile', 'C:\RTEST.DAT', ...
            'targetIp', '192.0.2.1', 'configSnapshot', fixture);
        data = zeros(5, fixtureInfo.signalCount+1);
        data(1:3, end-1) = fixtureInfo.schema_token;
        data(1:3, end) = [42.001;42.002;42.004];
        data(2:3, 1) = [0.1;0.2];
        % Distinct values on every axis, including the last/right-hand axis.
        data(3,1:count) = 1:count;
        decoded = struct('data', data);
        recording = DataRecorderModule('decode', modelName, decoded, session);
        assert(isequal(recording.t_target, data(1:3,end)));
        assert(max(abs(recording.time - [0;0.001;0.003])) < 1e-12);
        assert(isequal(size(recording.q_real), [3 count]));
        assert(recording.q_real(1,1) == 0);
        assert(isequal(recording.q_real(3,:), 1:count));
        retired = {'run_mode','operation_mode','command_mode', ...
            'chain_selection','controller_enable'};
        assert(~any(isfield(recording,retired)));
        assert(recording.metadata.paddingRowsRemoved == 2);
        assert(isequal(recording.metadata.sampleGapAfterRow, 2));
        assert(strcmp(recording.metadata.units.tau_real, 'drive raw unit'));
        bad = decoded;
        bad.data(2,end) = bad.data(1,end);
        expectError(@() DataRecorderModule('decode',modelName,bad,session), ...
            'DataRecorderModule:InvalidTargetTime');
        bad = decoded;
        bad.data(2,end-1) = 0;
        expectError(@() DataRecorderModule('decode',modelName,bad,session), ...
            'DataRecorderModule:InvalidSchemaToken');
        fprintf('RECORDER_DECODE_PASS: %d axes\n', count);
    end
    assignin('base','RUN_MODE',uint8(0));
    expectError(@() DataRecorderModule('start',modelName), ...
        'DataRecorderModule:HardwareOnly');
    offlineConfig = ProjectConfig;
    offlineConfig.RealTimeTargetConfig.target_ip = '';
    assignin('base','ProjectConfig',offlineConfig);
    assignin('base','RUN_MODE',uint8(1));
    expectError(@() DataRecorderModule('start',modelName), ...
        'DataRecorderModule:TargetIpEmpty');
    assignin('base','ProjectConfig',ProjectConfig);
    assignin('base','RUN_MODE',uint8(0));
    set_param(modelName,'SimulationCommand','update');
    fprintf('RECORDER_SIMULATION_UPDATE_PASS\n');
    ApplicationModule('open_panel',modelName);
    panel = findall(0,'Type','figure','Tag',['RobotApplicationPanel_' modelName]);
    if isempty(panel)
        panel = findall(0,'Type','figure','Name',['Robot Application Panel - ' modelName]);
    end
    assert(numel(panel)==1);
    buttons = {'StartRecordingButton','StopRecordingButton','SaveRecordingButton'};
    for k=1:numel(buttons)
        button = findall(panel,'Tag',buttons{k});
        assert(numel(button)==1);
        assert(strcmp(get(button,'Enable'),'off'));
    end
    ApplicationModule('close_panel',modelName);
    fprintf('RECORDER_PANEL_PASS\n');
    assignin('base','RUN_MODE',uint8(1));
    set_param(modelName,'SimulationCommand','update');
    fprintf('RECORDER_HARDWARE_UPDATE_PASS (compile/update only, no execution)\n');
    fprintf('RECORDER_UNIT_PASS: six vectors only; all axes; target time/padding/guards/panel checks passed.\n');
    assignin('base','RUN_MODE',uint8(0));
    save_system(modelName);
    close_system(modelName,0);
    fprintf('RECORDER_ALL_TESTS_PASS\n');
    exit(0);
catch testError
    fprintf(2,'%s\n',getReport(testError,'extended','hyperlinks','off'));
    fprintf(2,'RECORDER_TEST_FAILED\n');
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
