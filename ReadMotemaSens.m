% Demo script for reading data from MotemaSens 
%
% The scritp generates the command to send, open a COM port and send it.
% Then, for a predefined number of times, plots the signals received 
% and finally stops the data transfer and close the COM port.
%
% v.1.0
% First version
%
% January 31st 2024
% OT Bioelettronica

close all;
clear all;
fclose all;

% ----------------- Change these parameters as you need ----------------- %
PlotTime = 1;       % Plot time in s
NumChEMG = 8;       % Channels to acquire (2, 4, 8 or 16)
NumChAcc = 1;       % Channels to acquire (2, 4, 8 or 16)
Fsamp = 2000;       % Sampling frequency in Hz (can be 2000, 4000, 8000, 160000)
NumCyc = 10;        % Plot cycles
Mode = 0;           % Working mode: 0 = EMG, 1 = Test Mode, 2 = Impedance check
Offset = 0.1;         % Plot offset in mV
ConvFact = 0.000286;% Conversion factor to get the signals in mV
SerialCOM = 'COM27'; % !!! ATTENTION: Set the proper COM !!!

% Estimates the total number of channels received depending on the mode
NumChTot = NumChEMG+NumChAcc;  % One is the ramp channel

% Number of samples for each plot cycle
NumSamples = Fsamp * PlotTime;

% COM buffer size
BufSize = Fsamp*PlotTime*2*NumChTot;

% COM settings and open
s = serialport(SerialCOM, 921600, "timeout", 8);
set(s, 'InputBufferSize', BufSize);

% Start data transfer by setting the GO bit = 1
ControlByte = 129;

% Send the command string to MotemaSens
write(s, ControlByte, 'uint8');

figure; %('units','normalized','outerposition',[0 0 1 1])

% Time estimation
tstart = tic;

for j=1:NumCyc

    j
    
    % wait the desired amount of time
    while toc(tstart) <= PlotTime
        pause(0.001);
    end
    
    % Read data from the COM
    Temp = read(s, NumChTot * NumSamples,'int16');

    Sig = reshape(Temp,[NumChTot, NumSamples]);

    % EMG signal plot
    for i = 7 : NumChEMG
        plot(Sig(i,:)*ConvFact + Offset*i, 'k')
        hold on;
    end
    hold off;

    ylabel('EMG(mV)')
    xlabel('Time(s)')

    drawnow
end

ControlByte = 128;

% Send the stop command string MotemaSens
write(s, ControlByte, 'uint8');

clear s;