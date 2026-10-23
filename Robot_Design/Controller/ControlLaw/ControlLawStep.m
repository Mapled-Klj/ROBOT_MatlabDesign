function [q_cmd, tau_cmd, operation_mode_cmd] = ControlLawStep( ...
        q_ref, dq_ref, ddq_ref, q_real, dq_real, ddq_real, tau_real, ...
        run_mode, operation_mode, controller_enable, apply_sequence)
%CONTROLLAWSTEP Own motion re-arming, stop-position memory and mode selection.
%#codegen
% Application sends a requested mode. Controller sends the effective mode
% to Interface. Safety supplies only a Boolean permission. Hardware torque
% control and hardware trajectory execution remain reserved for commissioning.

persistent armed stopPosition lastApply previousSafety hasExecuted
safe = logical(controller_enable);
currentApply = uint32(apply_sequence);
if isempty(armed)
    armed = false;
    stopPosition = q_real;
    lastApply = currentApply;
    previousSafety = safe;
    hasExecuted = false;
end
applyRequested = currentApply ~= lastApply;
lastApply = currentApply;

if ~safe
    if previousSafety || armed
        stopPosition = q_real;
    end
    armed = false;
elseif ~previousSafety
    % Clear grants permission but never executes a stale or simultaneous Apply.
    armed = false;
elseif applyRequested
    armed = true;
    hasExecuted = true;
end
previousSafety = safe;

tau_cmd = zeros(size(q_real));
if ~safe || ~armed
    if safe && ~hasExecuted
        % Track startup feedback until first Apply; never command stored zero.
        stopPosition = q_real;
    end
    q_cmd = stopPosition;
    operation_mode_cmd = int8(8);
    return;
end

operation_mode_cmd = int8(operation_mode);
q_cmd = q_real;
if uint8(run_mode) == uint8(0) && operation_mode_cmd == int8(8)
    q_cmd = q_ref;
end

% Preserve the common Controller boundary for later control-law algorithms.
unusedSignals = sum(dq_ref) + sum(ddq_ref) + sum(dq_real) + ...
    sum(ddq_real) + sum(tau_real); %#ok<NASGU>
end
