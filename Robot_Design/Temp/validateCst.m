function validateCst
root='C:\Users\Maple Leaf\Desktop\Robot_Matlab\Robot_Design'; model='robot_control';
try
    cd(fullfile(root,'Temp')); set(0,'DefaultFigureVisible','off');
    try, sldiagviewer.diary(fullfile(root,'Temp','CST_diagnostics.txt')); catch, end
    addpath(fullfile(root,'Initialization'));
    load_system(fullfile(root,[model '.slx']));
    [robot,config]=initializeProject([],model,'load');
    config=SystemConfig(robot,model,'refresh_values');
    assert(~config.ControllerConfig.cst_ready);
    assert(all(config.ControllerConfig.cst_parameters(:,1)==0));
    ApplicationModule(model,'update_cst_path',robot,config);
    ControllerModule(model,'update_cst_path',robot,config);
    InterfaceModule(model,'update_cst_path',robot,config);
    save_system(model);
    fprintf('CST_INTERFACES_SAVED\n');
    testNumeric;
    testCodegen(root);
    recorder=DataRecorderModule('validate',model,config,'Static');
    assert(strcmp(recorder.torqueFeedbackUnit,'N*m'));
    assert(isequal(recorder.fields,{'q_real','dq_real','ddq_real','tau_real','q_cmd','tau_cmd'}));
    [g,valid]=GravityCompensation(zeros(numel(config.HardwareConfig.axes),1), ...
        config.DynamicsParameters.inertial_parameters);
    assert(~valid && all(g==0));
    assignin('base','RUN_MODE',uint8(0));
    set_param(model,'SimulationCommand','update');
    fprintf('CST_R2018A_SIMULATION_UPDATE_PASS\n');
    assignin('base','RUN_MODE',uint8(1));
    set_param(model,'SimulationCommand','update');
    fprintf('CST_R2018A_HARDWARE_UPDATE_PASS_NO_EXECUTION\n');
    assignin('base','RUN_MODE',uint8(0));
    testPanel(model,root);
    save_system(model); close_system(model,0);
    fprintf('CST_ALL_TESTS_PASS_NO_TARGET_CONNECTION\n'); exit(0);
catch e
    try, sldiagviewer.diary('off'); catch, end
    try
        diagnostics=sllastdiagnostic;
        for k=1:numel(diagnostics), fprintf(2,'DIAGNOSTIC: %s\n',diagnostics(k).Message); end
        chart=sfroot; chart=chart.find('-isa','Stateflow.EMChart','Path', ...
            [model '/Controller/Control Law/Command Law']);
        data=chart.find('-isa','Stateflow.Data');
        for k=1:numel(data)
            fprintf('CHART_DATA %s %s %s size=%s\n',data(k).Name,data(k).Scope, ...
                data(k).DataType,data(k).Props.Array.Size);
        end
    catch
    end
    fprintf(2,'%s\n',getReport(e,'extended','hyperlinks','off'));
    fprintf(2,'CST_TEST_FAILED\n'); exit(1);
end
end

function testNumeric
for n=[1 6 14 17]
    for dt=[.001 .004]
        clear ControlLawStep;
        q=ones(n,1)*.1; z=zeros(n,1); dq=ones(n,1); measured=ones(n,1)*12;
        modes=int8(8*ones(n,1)); mask=false(n,1); mask(1:2:end)=true; mask(end)=true;
        parameters=repmat([0 2 30 10 20],n,1); settings=[2;2]; gravity=ones(n,1)*10;
        ControlLawStep(q,z,z,q,dq,z,measured,1,10,true,uint32(0), ...
            mask,modes,gravity,true,parameters,settings,dt);
        [qc,tau,cmd,state]=ControlLawStep(q,z,z,q,dq,z,measured,1,10,true,uint32(1), ...
            mask,modes,gravity,true,parameters,settings,dt);
        assert(isequal(qc,q)); assert(all(cmd(mask)==10)); assert(all(cmd(~mask)==8));
        assert(all(tau(mask)==12)); assert(all(tau(~mask)==0)); assert(all(state(mask)==1));
        modes(mask)=int8(10);
        [~,tau]=ControlLawStep(q,z,z,q,dq,z,measured,1,10,true,uint32(1), ...
            mask,modes,gravity,true,parameters,settings,dt);
        assert(all(tau(mask)==12)); previous=tau;
        for k=1:round(2/dt)
            [~,tau,cmd,state]=ControlLawStep(q,z,z,q,dq,z,measured,1,10,true,uint32(1), ...
                mask,modes,gravity,true,parameters,settings,dt);
            assert(all(abs(tau-previous)<=10*dt+1e-10)); previous=tau;
        end
        assert(max(abs(tau(mask)-8))<1e-8); assert(all(state(mask)==3));
        % Safety returns modes immediately while preserving support torque
        % until the feedback confirms CSP; Clear alone never resumes CST.
        [qc,stopped,cmd]=ControlLawStep(q,z,z,q,dq,z,measured,1,10,false,uint32(1), ...
            mask,modes,gravity,true,parameters,settings,dt);
        assert(isequal(qc,q) && all(cmd==8)); assert(all(abs(stopped(mask)-8)<1e-8));
        modes(:)=int8(8);
        [~,tau,cmd]=ControlLawStep(q,z,z,q,dq,z,measured,1,10,true,uint32(2), ...
            mask,modes,gravity,true,parameters,settings,dt);
        assert(all(cmd==8) && all(tau==0));
        [~,tau,cmd]=ControlLawStep(q,z,z,q,dq,z,measured,1,10,true,uint32(3), ...
            mask,modes,gravity,true,parameters,settings,dt);
        assert(all(cmd(mask)==10) && all(tau(mask)==12));
        fprintf('CST_TAKEOVER_SAFETY_PASS axes=%d Ts=%.3g\n',n,dt);
    end
    clear ControlLawStep;
    q=ones(n,1)*.1; z=zeros(n,1); modes=int8(8*ones(n,1)); mask=true(n,1);
    parameters=repmat([0 2 30 10 20],n,1); settings=[2;.01];
    ControlLawStep(q,z,z,q,z,z,z,1,10,true,uint32(0),mask,modes,z,false,parameters,settings,.001);
    [~,tau,cmd,state]=ControlLawStep(q,z,z,q,z,z,z,1,10,true,uint32(1), ...
        mask,modes,z,false,parameters,settings,.001);
    assert(all(cmd==8) && all(tau==0) && all(state==5));
    clear ControlLawStep;
    ControlLawStep(q,z,z,q,z,z,z,1,10,true,uint32(0),mask,modes,z,true,parameters,settings,.001);
    for k=1:15
        [~,~,cmd,state]=ControlLawStep(q,z,z,q,z,z,z,1,10,true,uint32(1), ...
            mask,modes,z,true,parameters,settings,.001);
    end
    assert(all(cmd==8) && all(state==5));
    % The legacy CSP API remains identical across run_mode=0/1.
    for run=[0 1]
        clear ControlLawStep;
        ControlLawStep(q,z,z,q,z,z,z,run,8,true,uint32(0));
        [qc,tau,cmd]=ControlLawStep(q+.02,z,z,q,z,z,z,run,8,true,uint32(1));
        assert(isequal(qc,q+.02) && all(tau==0) && all(cmd==8));
    end
    fprintf('CST_PLACEHOLDER_TIMEOUT_AND_CSP_PASS axes=%d\n',n);
end
end

function testPanel(model,root)
ApplicationModule('open_panel',model);
panel=findall(0,'Type','figure','Name',['Robot Application Panel - ' model]);
data=guidata(panel); stop(data.timer);
assert(numel(findall(panel,'Style','checkbox'))==double(data.info.axisCount));
before=get_param([model '/Application/Operation Mode'],'Value');
set(data.operationModePopup,'Value',2);
callback=get(data.operationModePopup,'Callback'); callback(data.operationModePopup,[]);
assert(strcmp(get_param([model '/Application/Operation Mode'],'Value'),before));
set(data.cstJointControls{1}(1),'Value',1);
set(data.cstJointControls{end}(end),'Value',1);
callback=get(data.cstJointControls{1}(1),'Callback'); callback([],[]);
assert(strcmp(get(data.applyButton,'Enable'),'off')); % placeholder stays blocked
assert(strcmp(get(data.applyButton,'String'),'Start Selected CST'));
set(panel,'PaperPositionMode','auto');
print(panel,fullfile(root,'Temp','CST_Panel.png'),'-dpng','-r96');
% Exercise selection publication only in this stopped, offline test process.
% No run-mode callback, target API, or robot execution is invoked.
data.info.cstReady=true; guidata(panel,data); set(data.runModePopup,'Value',2);
callback=get(data.cstJointControls{1}(1),'Callback'); callback([],[]);
assert(strcmp(get(data.applyButton,'Enable'),'on'));
callback=get(data.applyButton,'Callback'); callback([],[]);
mask=eval(get_param([model '/Application/CST Selection'],'Value'));
assert(sum(mask)==2 && mask(1) && mask(end));
sequence=get_param([model '/Application/Apply Sequence'],'Value');
callback=get(data.returnCspButton,'Callback'); callback([],[]);
assert(strcmp(get_param([model '/Application/Operation Mode'],'Value'),'int8(8)'));
assert(strcmp(get_param([model '/Application/Apply Sequence'],'Value'),sequence));
set_param([model '/Application/Apply Sequence'],'Value','uint32(0)');
ApplicationModule('close_panel',model);
fprintf('CST_MULTIPLE_JOINT_PANEL_AND_EXPLICIT_START_PASS\n');
end

function testCodegen(root)
n=6; q=zeros(n,1); mode=int8(8*ones(n,1)); p=repmat([0 2 30 10 20],n,1);
config=coder.config('lib'); config.GenCodeOnly=true; config.EnableVariableSizing=false;
args={q,q,q,q,q,q,q,uint8(1),int8(10),true,uint32(0),false(n,1), ...
    mode,q,true,p,[2;2],.001};
codegen('-config',config,'ControlLawStep','-args',args,'-d',fullfile(root,'Temp','CST_Codegen'));
fprintf('CST_FIXED_SIZE_C_CODEGEN_PASS\n');
end
