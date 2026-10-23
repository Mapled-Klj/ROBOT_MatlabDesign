function qGoal = IKSolver(packedInput, pathJointCount, pathData, ...
        qLower, qUpper, maxIterations, damping, ...
        positionTolerance, orientationTolerance, maxJointStep)
%IKSOLVER Code-generation compatible serial-chain inverse kinematics.
%
% This function contains only fixed-size numeric operations supported by a
% Simulink MATLAB Function block. URDF parsing and chain construction are
% completed by ControllerModule before code generation. pathData stores one
% 11-column record per URDF path joint and configured chain:
%   [type axisIndex xyz(1:3) rpy(1:3) axis(1:3)]
%
% packedInput is:
%   [pose_goal(:); q_real(:); command_mode; chain_selection]
% pose_goal uses [x y z qw qx qy qz] for each configured chain.

%#codegen

axisCount = numel(qLower);
chainCount = numel(pathJointCount);
poseWidth = 7 * chainCount;
inputVector = double(packedInput(:));
qSeed = zeros(axisCount, 1);
for axisIndex = 1:axisCount
    qSeed(axisIndex) = inputVector(poseWidth + axisIndex);
end
qGoal = qSeed;

commandMode = floor(inputVector(poseWidth + axisCount + 1) + 0.5);
chainSelection = floor(inputVector(poseWidth + axisCount + 2) + 0.5);
if (commandMode ~= 2 && commandMode ~= 3) || ...
        chainSelection < 1 || chainSelection > chainCount
    return;
end

selectedPose = zeros(7, 1);
poseOffset = (chainSelection - 1) * 7;
for poseIndex = 1:7
    selectedPose(poseIndex) = inputVector(poseOffset + poseIndex);
end

persistent cachedQ cachedPose cachedChain cacheState
if isempty(cacheState)
    cachedQ = zeros(axisCount, 1);
    cachedPose = zeros(7, 1);
    cachedChain = 0;
    cacheState = uint8(0);
end

targetChanged = cachedChain ~= chainSelection;
for poseIndex = 1:7
    if abs(selectedPose(poseIndex) - cachedPose(poseIndex)) > 1e-12
        targetChanged = true;
    end
end
if ~targetChanged
    if cacheState == uint8(1)
        qGoal = applySelectedChain(qGoal, cachedQ, chainSelection, ...
            pathJointCount, pathData);
    end
    return;
end

cachedPose = selectedPose;
cachedChain = chainSelection;
cacheState = uint8(2); % Invalid until convergence.

quaternion = selectedPose(4:7);
quaternionNorm = sqrt(sum(quaternion .* quaternion));
if quaternionNorm < 1e-12 || ~allFinite(quaternion)
    return;
end
quaternion = quaternion / quaternionNorm;
desiredRotation = quaternionToRotation(quaternion);
desiredPosition = selectedPose(1:3);
if ~allFinite(desiredPosition)
    return;
end

qWork = qSeed;
bestQ = qWork;
bestMetric = realmax;
converged = false;

for iteration = 1:maxIterations
    [currentPosition, currentRotation, jacobian] = ...
        forwardJacobian(qWork, chainSelection, pathJointCount, pathData);
    positionError = desiredPosition - currentPosition;
    orientationError = rotationError(currentRotation, desiredRotation);
    positionErrorNorm = sqrt(sum(positionError .* positionError));
    orientationErrorNorm = sqrt(sum(orientationError .* orientationError));
    metric = positionErrorNorm + orientationErrorNorm;
    if metric < bestMetric
        bestMetric = metric;
        bestQ = qWork;
    end
    if positionErrorNorm <= positionTolerance && ...
            orientationErrorNorm <= orientationTolerance
        converged = true;
        bestQ = qWork;
        break;
    end

    taskError = [positionError; orientationError];
    regularized = jacobian * jacobian.' + ...
        (damping * damping) * eye(6);
    jointIncrement = jacobian.' * (regularized \ taskError);
    if ~allFinite(jointIncrement)
        break;
    end
    largestStep = max(abs(jointIncrement));
    if largestStep > maxJointStep
        jointIncrement = jointIncrement * (maxJointStep / largestStep);
    end
    qWork = updateSelectedChain(qWork, jointIncrement, ...
        chainSelection, pathJointCount, pathData, qLower, qUpper);
end

if ~converged
    [currentPosition, currentRotation] = ...
        forwardJacobian(bestQ, chainSelection, pathJointCount, pathData);
    positionError = desiredPosition - currentPosition;
    orientationError = rotationError(currentRotation, desiredRotation);
    positionErrorNorm = sqrt(sum(positionError .* positionError));
    orientationErrorNorm = sqrt(sum(orientationError .* orientationError));
    % An unreachable target leaves the robot at q_real.
    converged = positionErrorNorm <= 10 * positionTolerance && ...
        orientationErrorNorm <= 10 * orientationTolerance;
end

if converged
    cachedQ = bestQ;
    cacheState = uint8(1);
    qGoal = applySelectedChain(qGoal, cachedQ, chainSelection, ...
        pathJointCount, pathData);
end
end

function q = updateSelectedChain(q, increment, chainIndex, ...
        pathJointCount, pathData, qLower, qUpper)
columnOffset = (chainIndex - 1) * 11;
for pathIndex = 1:pathJointCount(chainIndex)
    axisIndex = floor(pathData(pathIndex, columnOffset + 2) + 0.5);
    if axisIndex > 0
        value = q(axisIndex) + increment(axisIndex);
        if value < qLower(axisIndex)
            value = qLower(axisIndex);
        elseif value > qUpper(axisIndex)
            value = qUpper(axisIndex);
        end
        q(axisIndex) = value;
    end
end
end

function q = applySelectedChain(q, cachedQ, chainIndex, ...
        pathJointCount, pathData)
columnOffset = (chainIndex - 1) * 11;
for pathIndex = 1:pathJointCount(chainIndex)
    axisIndex = floor(pathData(pathIndex, columnOffset + 2) + 0.5);
    if axisIndex > 0
        q(axisIndex) = cachedQ(axisIndex);
    end
end
end

function [endPosition, endRotation, jacobian] = forwardJacobian( ...
        q, chainIndex, pathJointCount, pathData)
axisCount = numel(q);
jointOrigin = zeros(3, axisCount);
jointAxis = zeros(3, axisCount);
jointType = zeros(axisCount, 1);
transform = eye(4);
columnOffset = (chainIndex - 1) * 11;

for pathIndex = 1:pathJointCount(chainIndex)
    typeCode = floor(pathData(pathIndex, columnOffset + 1) + 0.5);
    axisIndex = floor(pathData(pathIndex, columnOffset + 2) + 0.5);
    xyz = pathData(pathIndex, columnOffset + (3:5)).';
    rpy = pathData(pathIndex, columnOffset + (6:8)).';
    localAxis = pathData(pathIndex, columnOffset + (9:11)).';
    transform = transform * originTransform(xyz, rpy);
    if typeCode == 1 || typeCode == 2
        jointOrigin(:, axisIndex) = transform(1:3, 4);
        jointAxis(:, axisIndex) = transform(1:3, 1:3) * localAxis;
        jointType(axisIndex) = typeCode;
        if typeCode == 1
            transform = transform * rotationTransform(localAxis, q(axisIndex));
        else
            transform = transform * translationTransform(localAxis * q(axisIndex));
        end
    end
end

endPosition = transform(1:3, 4);
endRotation = transform(1:3, 1:3);
jacobian = zeros(6, axisCount);
for axisIndex = 1:axisCount
    if jointType(axisIndex) == 1
        jacobian(1:3, axisIndex) = ...
            cross3(jointAxis(:, axisIndex), ...
            endPosition - jointOrigin(:, axisIndex));
        jacobian(4:6, axisIndex) = jointAxis(:, axisIndex);
    elseif jointType(axisIndex) == 2
        jacobian(1:3, axisIndex) = jointAxis(:, axisIndex);
    end
end
end

function transform = originTransform(xyz, rpy)
roll = rpy(1);
pitch = rpy(2);
yaw = rpy(3);
cr = cos(roll); sr = sin(roll);
cp = cos(pitch); sp = sin(pitch);
cy = cos(yaw); sy = sin(yaw);
rotation = [cy*cp, cy*sp*sr-sy*cr, cy*sp*cr+sy*sr; ...
            sy*cp, sy*sp*sr+cy*cr, sy*sp*cr-cy*sr; ...
            -sp,   cp*sr,            cp*cr];
transform = eye(4);
transform(1:3, 1:3) = rotation;
transform(1:3, 4) = xyz;
end

function transform = rotationTransform(axis, angle)
axisNorm = sqrt(sum(axis .* axis));
unitAxis = axis / axisNorm;
x = unitAxis(1); y = unitAxis(2); z = unitAxis(3);
c = cos(angle); s = sin(angle); v = 1 - c;
rotation = [x*x*v+c,   x*y*v-z*s, x*z*v+y*s; ...
            y*x*v+z*s, y*y*v+c,   y*z*v-x*s; ...
            z*x*v-y*s, z*y*v+x*s, z*z*v+c];
transform = eye(4);
transform(1:3, 1:3) = rotation;
end

function transform = translationTransform(translation)
transform = eye(4);
transform(1:3, 4) = translation;
end

function error = rotationError(currentRotation, desiredRotation)
error = 0.5 * ( ...
    cross3(currentRotation(:, 1), desiredRotation(:, 1)) + ...
    cross3(currentRotation(:, 2), desiredRotation(:, 2)) + ...
    cross3(currentRotation(:, 3), desiredRotation(:, 3)));
end

function value = cross3(a, b)
value = [a(2)*b(3) - a(3)*b(2); ...
         a(3)*b(1) - a(1)*b(3); ...
         a(1)*b(2) - a(2)*b(1)];
end

function rotation = quaternionToRotation(quaternion)
% Quaternion order is [qw qx qy qz].
w = quaternion(1);
x = quaternion(2);
y = quaternion(3);
z = quaternion(4);
rotation = [ ...
    1 - 2*(y*y + z*z), 2*(x*y - z*w),     2*(x*z + y*w); ...
    2*(x*y + z*w),     1 - 2*(x*x + z*z), 2*(y*z - x*w); ...
    2*(x*z - y*w),     2*(y*z + x*w),     1 - 2*(x*x + y*y)];
end

function finite = allFinite(values)
finite = true;
for valueIndex = 1:numel(values)
    if ~isfinite(values(valueIndex))
        finite = false;
    end
end
end
