#include "audio.h"

Audio::Audio()
    : i2s(I2S_NUM_1), playTask(new TaskHandle_t()), queue(new Queue(AUDIO_BUFFERSIZE * 3, true))
{
}

Audio::~Audio()
{
  delete this->queue;
  delete this->playTask;
}

void Audio::begin()
{
  if (!this->isInstalled)
  {
    this->i2s.setPins(PIN_IIS_BCLK, PIN_IIS_WCLK, PIN_IIS_DOUT);

    if (!this->i2s.begin(I2S_MODE_STD, AUDIO_SAMPLERATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_MONO, static_cast<int8_t>(I2S_STD_SLOT_RIGHT)))
    {
      log_e("[AUDIO] Failed to initialize I2S");
      return;
    }

    this->isInstalled = true;
  }
}

void Audio::playSound(void *p)
{
  Audio *self = (Audio *)p;
  unsigned long start = millis();

  size_t sampleSize = sizeof(uint16_t) * self->size;
  uint16_t* sample = new uint16_t[self->size];

  for (size_t i = 0; i < self->size; i++)
  {
    sample[i] = (self->data[i] & 0x00FF) << 8;
    sample[i] += 0x8000;
  }

  self->i2s.write(sample, sampleSize);

  log_d("[AUDIO] Play sound: %dms", millis() - start);

  delete[] sample;
  delete[] self->data;

  self->isPlaying = false;
  self->size = 0;

  vTaskDelete(*self->playTask);
}

void Audio::pushAudio(uint8_t *data, size_t size)
{
  if (!this->isPlaying)
  {
    this->data = new uint8_t[size];
    this->size = size;
    this->isPlaying = true;

    memcpy(this->data, data, size);
    xTaskCreatePinnedToCore(Audio::playSound, "playSound", 4096, this, 1, this->playTask, 0);
  }
}

void Audio::loop()
{
  QueueItem *current = this->queue->current();

  if (current)
  {
    if (millis() < current->start)
      return;

    if (millis() < current->end)
      this->pushAudio(current->data, current->size);

    this->queue->next();
  }
}
