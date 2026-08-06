import torch
import evaluate
import numpy as np
from typing import Dict, Any
from datasets import load_dataset
from transformers import AutoTokenizer, AutoModelForSeq2SeqLM, TrainingArguments, Trainer


MODEL_NAME = "Helsinki-NLP/opus-mt-en-fr"
MAX_LENGTH = 64
DATASET_SIZE = 20000


def get_device() -> torch.device:
    """Return best available device (MPS > CPU)."""
    if torch.backends.mps.is_available():
        return torch.device("mps")
    return torch.device("cpu")


def load_data():
    dataset = load_dataset("opus_books", "en-fr")

    dataset = dataset["train"].select(range(DATASET_SIZE))
    dataset = dataset.train_test_split(test_size=0.1)

    return dataset


def load_model(device: torch.device):
    tokenizer = AutoTokenizer.from_pretrained(MODEL_NAME)
    model = AutoModelForSeq2SeqLM.from_pretrained(MODEL_NAME)
    model.to(device)
    return tokenizer, model


def preprocess_function(examples, tokenizer):
    inputs = [ex["en"] for ex in examples["translation"]]
    targets = [ex["fr"] for ex in examples["translation"]]

    model_inputs = tokenizer(inputs, max_length=MAX_LENGTH, truncation=True, padding="max_length")

    labels = tokenizer(text_target=targets, max_length=MAX_LENGTH, truncation=True, padding="max_length")

    model_inputs["labels"] = labels["input_ids"]
    return model_inputs


def compute_metrics(eval_preds):
    metric = evaluate.load("sacrebleu")

    preds, labels = eval_preds

    decoded_preds = tokenizer.batch_decode(preds, skip_special_tokens=True)

    labels = np.where(labels != -100, labels, tokenizer.pad_token_id)
    decoded_labels = tokenizer.batch_decode(labels, skip_special_tokens=True)

    return metric.compute(predictions=decoded_preds, references=[[l] for l in decoded_labels])


def train():
    global tokenizer

    device = get_device()
    print(f"Using device: {device}")

    dataset = load_data()
    tokenizer, model = load_model(device)

    tokenized_dataset = dataset.map(lambda x: preprocess_function(x, tokenizer), batched=True)

    args = TrainingArguments(
        output_dir="./nmt_model",
        per_device_train_batch_size=4,
        per_device_eval_batch_size=4,
        learning_rate=2e-5,
        num_train_epochs=1,
        logging_steps=50,
    )

    trainer = Trainer(
        model=model,
        args=args,
        train_dataset=tokenized_dataset["train"],
        eval_dataset=tokenized_dataset["test"],
        processing_class=tokenizer,
        compute_metrics=compute_metrics,
    )

    trainer.train()
    trainer.save_model("./nmt_model")


if __name__ == "__main__":
    train()
