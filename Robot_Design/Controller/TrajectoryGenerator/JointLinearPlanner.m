function [q_ref, dq_ref, ddq_ref] = JointLinearPlanner( ...
        q_goal, q_goal_ik, q_real, dq_real, velocity_limit, Ts, ...
        command_mode, chain_selection, chain_axis_map)
%JOINTLINEARPLANNER Generate joint references for the selected chain.
%#codegen
%
% command_mode:
%   1 - q_goal is the joint-space target.
%   2 - q_goal_ik is the IK result for pose_goal.
%   3 - q_goal_ik is the sampled Cartesian-path IK result.
%
% Only the selected kinematic chain is commanded. Every other configured
% axis follows q_real so changing one arm cannot move another arm.

q_ref = q_real;
dq_ref = zeros(size(q_real));
ddq_ref = zeros(size(q_real));

selectedChain = floor(double(chain_selection));
if selectedChain < 1 || selectedChain > size(chain_axis_map, 2)
    return;
end

modeValue = floor(double(command_mode));
if modeValue == 1
    target = q_goal;
elseif modeValue == 2 || modeValue == 3
    target = q_goal_ik;
else
    return;
end

sampleTime = double(Ts);
if sampleTime <= 0
    return;
end

for axisIndex = 1:numel(q_real)
    if chain_axis_map(axisIndex, selectedChain) == 0
        continue;
    end

    maximumStep = abs(velocity_limit(axisIndex)) * sampleTime;
    delta = target(axisIndex) - q_real(axisIndex);
    if delta > maximumStep
        step = maximumStep;
    elseif delta < -maximumStep
        step = -maximumStep;
    else
        step = delta;
    end

    q_ref(axisIndex) = q_real(axisIndex) + step;
    dq_ref(axisIndex) = step / sampleTime;
    ddq_ref(axisIndex) = ...
        (dq_ref(axisIndex) - dq_real(axisIndex)) / sampleTime;
end
end
