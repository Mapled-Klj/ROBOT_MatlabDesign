function validateIKMotion
projectRoot='C:\Users\Maple Leaf\Desktop\Robot_Matlab\Robot_Design';
modelName='robot_control';
try
    cd(fullfile(projectRoot,'Temp'));
    set(0,'DefaultFigureVisible','off');
    addpath(fullfile(projectRoot,'Initialization'));
    load_system(fullfile(projectRoot,[modelName '.slx']));
    [RobotModel,ProjectConfig]=initializeProject([],modelName,'load');
    info=ControllerModule(modelName,'update_motion_path',RobotModel,ProjectConfig);
    save_system(modelName);
    fprintf('IK_MOTION_SAVED\n');
    assert(ProjectConfig.Ts==0.001);
    assert(all([ProjectConfig.HardwareConfig.masters.sample_time]==0.001));
    recorder=DataRecorderModule('validate',modelName,ProjectConfig);
    assert(isequal(recorder.fields,{'q_real','dq_real','ddq_real','tau_real','q_cmd','tau_cmd'}));
    testPlanner;
    testControlLaw;
    testSmallRobots;
    testRealRobot(RobotModel,ProjectConfig,info,projectRoot);
    testCodeGeneration(info,ProjectConfig,projectRoot);
    assignin('base','RUN_MODE',uint8(0));
    set_param(modelName,'SimulationCommand','update');
    fprintf('IK_SIMULATION_UPDATE_PASS\n');
    assignin('base','RUN_MODE',uint8(1));
    set_param(modelName,'SimulationCommand','update');
    fprintf('IK_HARDWARE_UPDATE_PASS_NO_EXECUTION\n');
    assignin('base','RUN_MODE',uint8(0));
    set_param(modelName,'SimulationCommand','update');
    testPanelSimulation(modelName,RobotModel,ProjectConfig,info,projectRoot);
    set_param(modelName,'StopTime','inf');
    ApplicationModule('close_panel',modelName);
    SimulationModule('close_visualizer');
    % Do not ship targets/counters selected by this validation run.
    defaults=ApplicationModule(modelName,'validate',RobotModel,ProjectConfig);
    set_param([modelName '/Application/Joint Goal'],'Value',mat2str(defaults.defaultQGoal,17));
    set_param([modelName '/Application/Pose Goal'],'Value',mat2str(defaults.defaultPoseGoal,17));
    set_param([modelName '/Application/Command Mode'],'Value','uint8(1)');
    set_param([modelName '/Application/Chain Selection'],'Value','uint32(1)');
    set_param([modelName '/Application/Apply Sequence'],'Value','uint32(0)');
    set_param([modelName '/Application/Run Mode'],'Value','uint8(0)');
    assignin('base','RUN_MODE',uint8(0));
    save_system(modelName);
    close_system(modelName,0);
    fprintf('IK_MOTION_ALL_TESTS_PASS\n');
    exit(0);
catch caught
    fprintf(2,'%s\n',getReport(caught,'extended','hyperlinks','off'));
    fprintf(2,'IK_MOTION_TEST_FAILED\n');
    exit(1);
end
end

function testPlanner
for count=[1 6 14]
    clear JointLinearPlanner;
    q=zeros(count,1); z=q; goal=ones(count,1)*0.2;
    limit=ones(count,1)*0.1; map=ones(count,1); dt=0.001;
    JointLinearPlanner(goal,goal,q,z,limit,dt,1,1,map,uint32(0),true);
    for k=1:1000
        [ref,vel,~]=JointLinearPlanner(goal,goal,q,z,limit,dt,1,1,map,uint32(1),true);
        assert(all(abs(vel)<=limit+1e-10));
    end
    % q_real was held at zero throughout: reference must still advance.
    assert(max(abs(ref-0.1))<1e-10);
    [ref,~,~]=JointLinearPlanner(goal,goal,q,z,limit,dt,1,1,map,uint32(1),false);
    assert(isequal(ref,q));
    [ref,~,~]=JointLinearPlanner(goal,goal,q,z,limit,dt,1,1,map,uint32(1),true);
    assert(isequal(ref,q));
    q(:)=0.04;
    [ref,~,~]=JointLinearPlanner(goal,goal,q,z,limit,dt,1,1,map,uint32(2),true);
    assert(max(abs(ref-(0.04+0.0001)))<1e-10);
    fprintf('TIMED_PLANNER_PASS axes=%d\n',count);
end
clear JointLinearPlanner;
q=zeros(2,1); goal=[0.1;0.2]; map=ones(2,1); limits=[0.1;0.1];
JointLinearPlanner(goal,goal,q,q,limits,.001,1,1,map,uint32(0),true);
for k=1:1000
    ref=JointLinearPlanner(goal,goal,q,q,limits,.001,1,1,map,uint32(1),true);
end
assert(max(abs(ref-[.05;.1]))<1e-10); % synchronized endpoint arrival
end

function testControlLaw
q=[.1;.2]; ref=[.11;.22]; z=zeros(2,1);
for mode=[0 1]
    clear ControlLawStep;
    [command,torque,operation]=ControlLawStep(ref,z,z,q,z,z,z,mode,8,true,uint32(0));
    assert(isequal(command,q)&&all(torque==0)&&operation==8);
    command=ControlLawStep(ref,z,z,q,z,z,z,mode,8,true,uint32(1));
    assert(isequal(command,ref));
    command=ControlLawStep(ref,z,z,q,z,z,z,mode,8,false,uint32(1));
    assert(isequal(command,q));
    command=ControlLawStep(ref,z,z,q,z,z,z,mode,8,true,uint32(1));
    assert(isequal(command,q));
    command=ControlLawStep(ref,z,z,q,z,z,z,mode,8,true,uint32(2));
    assert(isequal(command,ref));
end
fprintf('SHARED_CSP_SAFETY_APPLY_PASS\n');
end

function testSmallRobots
clear IKSolver;
path=[1 1 0 0 0 0 0 0 0 0 1];
[q,ok,~,angleError]=IKSolver([0;0;0;0;0;0;1;0;2;1],1,path, ...
    -inf,inf,uint16(60),.03,1e-6,1e-6,.2);
assert(ok && abs(q-pi)<1e-6 && angleError<1e-6);
% Three collinear revolute joints: shortening along x has zero first-order
% gradient at the zero seed. A distinct bounded secondary seed is needed.
path=zeros(4,11);
path(1:3,1)=1; path(1:3,2)=(1:3).'; path(1:3,11)=1;
path(2:4,3)=1;
[q,ok]=IKSolver([2;0;0;1;0;0;0;zeros(3,1);2;1],4,path, ...
    -pi*ones(3,1),pi*ones(3,1),uint16(60),.03,1e-5,1e-5,.2);
assert(ok && abs(sum(q))<1e-5);
% A six-axis Cartesian+rotation chain (3 prismatic, 3 revolute).
path=zeros(6,11);
axes=eye(3);
for k=1:6
    path(k,1)=1+(k<=3); path(k,2)=k;
    path(k,9:11)=axes(mod(k-1,3)+1,:);
end
angles=[.2;-.3;.4];
R=eul2rotm(angles.','XYZ'); quat=rotm2quat(R);
pose=[.1;-.15;.2;quat(:)];
[q,ok]=IKSolver([pose;zeros(6,1);2;1],6,path, ...
    [-1;-1;-1;-pi;-pi;-pi],[1;1;1;pi;pi;pi],uint16(60),.03,1e-6,1e-6,.2);
assert(ok && max(abs(q(1:3)-pose(1:3)))<1e-6);
fprintf('IK_GENERIC_AXES_AND_180_DEGREE_PASS\n');
end

function testRealRobot(RobotModel,config,info,projectRoot)
S=load(fullfile(projectRoot,'Temp','IK_examples_probe.mat'),'examples');
assert(all([S.examples.success]));
for k=1:numel(S.examples)
    example=S.examples(k);
    chain=find(strcmp(info.chainNames,example.chain),1);
    poses=repmat([0;0;0;1;0;0;0],double(info.chainCount),1);
    poses((chain-1)*7+(1:7))=example.pose(:);
    seed=zeros(double(info.axisCount),1);
    [q,ok,pe,re]=solve(info,[poses;seed;2;chain]);
    assert(ok && pe<=info.ikPositionTolerance && re<=info.ikOrientationTolerance);
    actual=robotPose(RobotModel,config,q,chain);
    assert(norm(actual(1:3)-example.pose(1:3).')<=info.ikPositionTolerance*1.01);
    assert(2*acos(min(1,abs(actual(4:7).'*example.pose(4:7).')))<=info.ikOrientationTolerance*1.01);
    assert(all(q>=info.ikJointLower-1e-10)&&all(q<=info.ikJointUpper+1e-10));
    assert(all(q(info.chainAxisMap(:,chain)==0)==seed(info.chainAxisMap(:,chain)==0)));
end
poses(1:3)=[100;100;100];
[q,ok]=solve(info,[poses;seed;2;1]);
assert(~ok && isequal(q,seed));
fprintf('IK_CURRENT_ROBOT_ALL_EIGHT_POSES_AND_FAILURE_PASS\n');
end

function testCodeGeneration(info,config,projectRoot)
if ~license('test','MATLAB_Coder')
    fprintf('IK_C_CODEGEN_SKIPPED_NO_MATLAB_CODER_LICENSE\n');
    return;
end
cfg=coder.config('lib'); cfg.GenCodeOnly=true; cfg.GenerateReport=false;
cfg.EnableVariableSizing=false;
root=fullfile(projectRoot,'Temp','IK_Codegen');
q=zeros(double(info.axisCount),1);
poses=repmat([0;0;0;1;0;0;0],double(info.chainCount),1);
args={ [poses;q;2;1],info.ikPathJointCount,info.ikPathData, ...
    info.ikJointLower,info.ikJointUpper,info.ikMaxIterations,info.ikDamping, ...
    info.ikPositionTolerance,info.ikOrientationTolerance,info.ikMaxJointStep};
codegen('-config',cfg,'IKSolver','-args',args,'-d',fullfile(root,'IK'));
args={q,q,q,q,info.velocityLimit,config.Ts,1,1,info.chainAxisMap,uint32(0),true};
codegen('-config',cfg,'JointLinearPlanner','-args',args,'-d',fullfile(root,'Trajectory'));
args={q,q,q,q,q,q,q,uint8(0),int8(8),true,uint32(0)};
codegen('-config',cfg,'ControlLawStep','-args',args,'-d',fullfile(root,'ControlLaw'));
fprintf('IK_TRAJECTORY_CONTROLLAW_C_CODEGEN_PASS\n');
end

function testPanelSimulation(modelName,RobotModel,config,info,projectRoot)
S=load(fullfile(projectRoot,'Temp','IK_examples_probe.mat'),'examples');
ApplicationModule('open_panel',modelName);
fig=findall(0,'Type','figure','Name',['Robot Application Panel - ' modelName]);
assert(numel(fig)==1);
data=guidata(fig);
stop(data.timer);
for k=1:numel(data.poseEdits), assert(numel(data.poseEdits{k})==7); end
oldMode=get_param([modelName '/Application/Command Mode'],'Value');
set(data.commandModePopup,'Value',2);
invoke(data.commandModePopup);
assert(strcmp(get_param([modelName '/Application/Command Mode'],'Value'),oldMode));
assert(strcmp(get(data.applyButton,'String'),'Apply Selected pose_goal'));
print(fig,fullfile(projectRoot,'Temp','IK_ApplicationPanel.png'),'-dpng');
fprintf('IK_PANEL_POSE_INPUT_AND_DEFERRED_MODE_PASS\n');
sources=get_param([modelName '/Variant q_real'],'PortHandles');
port=sources.Outport(1);
oldLogging=get_param(port,'DataLogging');
oldLoggingName=get_param(port,'DataLoggingName');
oldLoggingNameMode=get_param(port,'DataLoggingNameMode');
oldSignalLogging=get_param(modelName,'SignalLogging');
set_param(port,'DataLogging','on','DataLoggingNameMode','Custom', ...
    'DataLoggingName','IKMotionQReal');
set_param(modelName,'SignalLogging','on','SignalLoggingName','logsout', ...
    'EnablePacing','off','StopTime','inf');
SimulationModule('close_visualizer'); % test only: do not render every frame
for chain=1:min(2,double(info.chainCount))
    index=find(strcmp({S.examples.chain},info.chainNames{chain}),1);
    example=S.examples(index);
    set_param(modelName,'StopTime','inf');
    set_param(modelName,'SimulationCommand','start');
    waitStatus(modelName,'running',90);
    set_param(modelName,'SimulationCommand','pause');
    waitStatus(modelName,'paused',90);
    data=guidata(fig);
    set(data.commandModePopup,'Value',2); invoke(data.commandModePopup);
    set(data.chainSelectionPopup,'Value',chain); invoke(data.chainSelectionPopup);
    for component=1:7
        set(data.poseEdits{chain}(component),'String',sprintf('%.12g',example.pose(component)));
    end
    runtime=get_param([modelName '/Simulation/Kinematic Feedback'],'RuntimeObject');
    seed=double(runtime.OutputPort(1).Data(:));
    poses=repmat([0;0;0;1;0;0;0],double(info.chainCount),1);
    poses((chain-1)*7+(1:7))=example.pose(:);
    [target,ok]=solve(info,[poses;seed;2;chain]); assert(ok);
    applied=feval(get(data.applyButton,'Callback'),data.applyButton,[]);
    if ~applied
        dialogs=findall(0,'Type','figure');
        for d=1:numel(dialogs)
            if dialogs(d)==fig, continue; end
            fprintf('UI_DIALOG: %s\n',get(dialogs(d),'Name'));
            textObjects=findall(dialogs(d),'Type','text');
            for t=1:numel(textObjects), disp(get(textObjects(t),'String')); end
            controls=findall(dialogs(d),'Style','text');
            for t=1:numel(controls), disp(get(controls(t),'String')); end
        end
    end
    assert(applied);
    currentTime=get_param(modelName,'SimulationTime');
    if ischar(currentTime), currentTime=str2double(currentTime); end
    selected=info.chainAxisMap(:,chain)~=0;
    duration=max(abs(target(selected)-seed(selected))./info.velocityLimit(selected));
    stopTime=currentTime+duration+0.03;
    set_param(modelName,'StopTime',num2str(stopTime,17));
    fprintf('IK_SIMULATION_RUNNING chain=%s duration=%.6f\n',info.chainNames{chain},duration);
    set_param(modelName,'SimulationCommand','continue');
    waitStatus(modelName,'stopped',240);
    log=evalin('base','logsout'); values=log.get('IKMotionQReal').Values;
    samples=squeeze(values.Data);
    if size(samples,2)~=double(info.axisCount), samples=samples.'; end
    final=samples(end,:).';
    actual=robotPose(RobotModel,config,final,chain);
    pe=norm(actual(1:3)-example.pose(1:3).');
    re=2*acos(min(1,abs(actual(4:7).'*example.pose(4:7).')));
    assert(pe<=info.ikPositionTolerance*1.05 && re<=info.ikOrientationTolerance*1.05);
    assert(max(abs(final(~selected)-seed(~selected)))<1e-8);
    assert(max(abs(final(selected)-seed(selected)))>10*pi/180);
    fprintf('IK_END_TO_END_PASS chain=%s position=%.9g orientation=%.9g\n', ...
        info.chainNames{chain},pe,re);
end
set_param(port,'DataLogging',oldLogging,'DataLoggingNameMode',oldLoggingNameMode, ...
    'DataLoggingName',oldLoggingName);
set_param(modelName,'SignalLogging',oldSignalLogging,'EnablePacing','on','PacingRate','1');
end

function invoke(control)
feval(get(control,'Callback'),control,[]);
end

function waitStatus(modelName,status,timeout)
clock=tic;
while ~strcmp(get_param(modelName,'SimulationStatus'),status)
    drawnow; pause(.02);
    if toc(clock)>timeout
        error('IKTest:Timeout','Waiting for simulation status %s.',status);
    end
end
end

function [q,ok,pe,re]=solve(info,input)
[q,ok,pe,re]=IKSolver(input,info.ikPathJointCount,info.ikPathData, ...
    info.ikJointLower,info.ikJointUpper,info.ikMaxIterations,info.ikDamping, ...
    info.ikPositionTolerance,info.ikOrientationTolerance,info.ikMaxJointStep);
end

function pose=robotPose(RobotModel,config,q,chain)
robot=RobotModel.rigidBodyTree; robot.DataFormat='column';
names={};
for k=1:numel(robot.Bodies)
    if ~strcmp(robot.Bodies{k}.Joint.Type,'fixed')
        names{end+1}=robot.Bodies{k}.Joint.Name; %#ok<AGROW>
    end
end
configuration=homeConfiguration(robot);
for k=1:numel(q)
    configuration(strcmp(names,config.HardwareConfig.axes(k).joint_name))=q(k);
end
chainConfig=config.IKConfig.chains(chain);
T=getTransform(robot,configuration,chainConfig.ee_link_name,chainConfig.base_link_name);
quaternion=rotm2quat(T(1:3,1:3));
pose=[T(1:3,4);quaternion(:)];
end
