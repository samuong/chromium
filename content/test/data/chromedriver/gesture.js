"use strict";

// XXX: For patent reasons, we might need to rename this (to "ActionChain", or
// is there something better?)
class Gesture {
  constructor() {
    this.inputSources = [];
    this.ticks = 0;
  }

  addInputSource(type) {
    var inputSource = new InputSource(type);
    this.inputSources.push(inputSource);
    return inputSource;
  }

  tick() {
    this.ticks++;
    for (var inputSource of this.inputSources)
      if (inputSource.actions.length < this.ticks)
        inputSource.pause();
  }

  build() {
    var actions = [];
    for (var inputSource of this.inputSources)
      actions.push(inputSource.build());
    return actions;
  }
}

class InputSource {
  constructor(type) {
    if (type != 'key' && type != 'pointer' && type != 'none')
      throw new Error('invalid input source type');
    if (type == 'pointer')
      this.parameters = {};
    this.type = type;
    this.actions = [];
    this.x = 0;
    this.y = 0;
  }

  withSubType(subType) {
    if (this.type != 'pointer')
      throw new Error(this.type + ' does not support sub-types');
    if (subType != 'mouse' && subType != 'pen' && subType != 'touch')
      throw new Error('invalid pointer sub-type');
    this.parameters['type'] = subType;
    return this;
  }

  move(x, y) {
    // XXX: might want to consider bounding x and y so that they are within the
    // viewport (or at least > 0?)
    this.x = x;
    this.y = y;
  }

  press(x, y) {
    this.move(x, y);
    var action = {type: 'pointerDown'};
    action.x = this.x;
    action.y = this.y;
    this.actions.push(action);
  }

  moveTo(x, y) {
    this.move(x, y);
    var action = {type: 'pointerMove'};
    action.x = this.x;
    action.y = this.y;
    this.actions.push(action);
  }

  moveBy(x, y) {
    this.moveTo(this.x + x, this.y + y);
  }

  release() {
    var action = {type: 'pointerUp'};
    this.actions.push(action);
  }

  pause() {
    var action = {type: 'pause'};
    this.actions.push(action);
  }

  build() {
    return {
      type: this.type,
      parameters: this.parameters,
      actions: this.actions,
    };
  }
}

function swipe() {
  var swipe = new Gesture();
  var firstFinger = swipe.addInputSource('pointer').withSubType('touch');
  var secondFinger = swipe.addInputSource('pointer').withSubType('touch');

  firstFinger.press(100, 110);
  secondFinger.press(100, 90);
  swipe.tick();

  for (var i = 0; i < 3; i++) {
    firstFinger.moveBy(0, 10);
    secondFinger.moveBy(0, -10);
    swipe.tick();
  }

  firstFinger.release();
  secondFinger.release();
  swipe.tick();

  return swipe;
}
